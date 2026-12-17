#include "NetworkProbe.hpp"

#include <switchu/file_log.hpp>
#include <switch.h>

#include <atomic>

namespace switchu::services {

namespace {

enum class State { Idle, Running, Done };

constexpr std::uint64_t kCleanupWaitNs = 200'000'000ULL;

alignas(0x1000) u8 s_stack[0x4000];
Thread s_thread;
bool s_threadCreated = false; // main thread only
std::atomic<State> s_state{State::Idle};
// Written by the worker before it publishes Done, read after seeing it.
NetworkProbe::Result s_result;

void probeThread(void*) {
    const u64 startTick = armGetSystemTick();
    bool connected = false;
    if (R_SUCCEEDED(nifmInitialize(NifmServiceType_User))) {
        NifmInternetConnectionStatus status = NifmInternetConnectionStatus_ConnectingUnknown1;
        connected = R_SUCCEEDED(nifmGetInternetConnectionStatus(nullptr, nullptr, &status)) &&
                    status == NifmInternetConnectionStatus_Connected;
        nifmExit();
    }
    s_result.connected = connected;
    s_result.elapsedMs = armTicksToNs(armGetSystemTick() - startTick) / 1'000'000ULL;
    s_state.store(State::Done, std::memory_order_release);
}

void joinFinishedThread() {
    if (!s_threadCreated)
        return;
    threadWaitForExit(&s_thread);
    threadClose(&s_thread);
    s_threadCreated = false;
}

} // namespace

void NetworkProbe::request() {
    if (s_state.load(std::memory_order_acquire) != State::Idle)
        return;

    s_state.store(State::Running, std::memory_order_relaxed);
    ::Result rc = threadCreate(&s_thread, probeThread, nullptr,
                             s_stack, sizeof(s_stack), 0x2C, 2);
    if (R_SUCCEEDED(rc)) {
        s_threadCreated = true;
        rc = threadStart(&s_thread);
        if (R_SUCCEEDED(rc))
            return;
        threadClose(&s_thread);
        s_threadCreated = false;
    }
    switchu::FileLog::log("[net-probe] thread failed: 0x%X", rc);
    s_state.store(State::Idle, std::memory_order_relaxed);
}

std::optional<NetworkProbe::Result> NetworkProbe::take() {
    if (s_state.load(std::memory_order_acquire) != State::Done)
        return std::nullopt;
    joinFinishedThread();
    const Result result = s_result;
    s_state.store(State::Idle, std::memory_order_relaxed);
    if (result.elapsedMs >= 1000)
        switchu::FileLog::log("[net-probe] nifm answered after %llu ms connected=%d",
                              static_cast<unsigned long long>(result.elapsedMs),
                              result.connected ? 1 : 0);
    return result;
}

void NetworkProbe::cleanup() {
    if (!s_threadCreated)
        return;
    if (R_FAILED(waitSingleHandle(s_thread.handle, kCleanupWaitNs))) {
        switchu::FileLog::log("[net-probe] nifm still busy at exit; not waiting for it");
        return;
    }
    joinFinishedThread();
    s_state.store(State::Idle, std::memory_order_relaxed);
}

} // namespace switchu::services
