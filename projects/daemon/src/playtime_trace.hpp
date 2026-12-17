#pragma once
#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <switch.h>
#include <switchu/file_log.hpp>

// Does Horizon count sleep as play time when a game was on screen?
//
// Reported on 2.16.2: a game left open through a week of sleep came out with
// the week on its play time. The total is PDM's, not ours, so this compares the
// two. While a game has the foreground the main loop adds up how long it ran
// awake and asleep; when it loses the foreground (HOME or exit) the total PDM
// reports is read again and the growth is set against both figures. With sleep
// in the stretch, PDM's own focus and power events go to the log as well: they
// say whether the game was ever taken out of focus before the console slept.
//
// Nothing has to be measured by hand: sleeping once with a game open and
// pressing HOME afterwards is enough. The PDM reads take a quarter of a second
// each, or longer, and run on a thread of their own.
namespace switchu::daemon::playtime_trace {

namespace detail {
struct Job {
    bool end = false; // false: only take the baseline
    u64 title = 0;
    u64 awakeNs = 0;
    u64 asleepNs = 0;
    u32 sleeps = 0;
};

// Main loop only.
inline u64 g_title = 0;
inline u64 g_lastTick = 0;
inline bool g_lastPending = false;
inline Job g_stretch{};

inline std::mutex g_mutex;
inline Job g_jobs[8];
inline u32 g_jobCount = 0;

// Worker only.
inline u64 g_baseTitle = 0;
inline u64 g_baseNs = 0;
inline PdmPlayEvent g_events[64];

inline Thread g_thread{};
inline bool g_threadStarted = false;
inline std::atomic<bool> g_threadRunning{false};
// True once power is being cut: nothing may be logged (written) after that.
inline bool (*g_quiet)() = nullptr;

// A pass this long with a sleep pending is the console asleep, as in the
// sleep trace.
inline constexpr u64 kFrozenNs = 2'000'000'000ULL;
// PDM writes the focus event on its own schedule.
inline constexpr u64 kSettleNs = 2'000'000'000ULL;
inline constexpr u64 kMinSleepS = 300;

inline void post(const Job& job) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_jobCount < sizeof(g_jobs) / sizeof(g_jobs[0]))
        g_jobs[g_jobCount++] = job;
}

inline bool take(Job& job) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (g_jobCount == 0) return false;
    job = g_jobs[0];
    for (u32 i = 1; i < g_jobCount; ++i) g_jobs[i - 1] = g_jobs[i];
    --g_jobCount;
    return true;
}

inline void logEvents(u64 title) {
    s32 total = 0, first = 0, last = -1;
    Result rc = pdmqryGetAvailablePlayEventRange(&total, &first, &last);
    if (R_FAILED(rc) || total <= 0 || last < first) {
        switchu::FileLog::log("[playtime-trace] event range rc=0x%X total=%d", rc, total);
        return;
    }
    constexpr s32 kCount = sizeof(g_events) / sizeof(g_events[0]);
    const s32 from = last - first + 1 > kCount ? last - kCount + 1 : first;
    s32 count = 0;
    rc = pdmqryQueryPlayEvent(from, g_events, last - from + 1, &count);
    if (R_FAILED(rc)) {
        switchu::FileLog::log("[playtime-trace] events rc=0x%X", rc);
        return;
    }
    for (s32 i = 0; i < count && i < kCount; ++i) {
        const PdmPlayEvent& event = g_events[i];
        const char* kind = nullptr;
        unsigned value = 0;
        if (event.play_event_type == PdmPlayEventType_PowerStateChange) {
            kind = "power";
            value = event.event_data.power_state_change.value;
        } else if (event.play_event_type == PdmPlayEventType_Applet) {
            const auto& applet = event.event_data.applet;
            const u64 id = (static_cast<u64>(applet.program_id[0]) << 32) | applet.program_id[1];
            if (id != title) continue;
            kind = "game";
            value = applet.event_type;
        } else {
            continue;
        }
        // steady is the one to subtract: the user clock can be set.
        switchu::FileLog::log("[playtime-trace]   event %d %s=%u steady=%llu user=%llu",
                              static_cast<int>(from + i), kind, value,
                              static_cast<unsigned long long>(event.timestamp_steady),
                              static_cast<unsigned long long>(event.timestamp_user));
    }
}

inline void run(const Job& job) {
    Result rc = pdmqryInitialize();
    if (R_FAILED(rc)) {
        switchu::FileLog::log("[playtime-trace] pdm:qry rc=0x%X", rc);
        return;
    }
    PdmPlayStatistics stats{};
    rc = pdmqryQueryPlayStatisticsByApplicationId(job.title, true, &stats);
    const bool ok = R_SUCCEEDED(rc);
    const bool haveBase = g_baseTitle == job.title;
    if (!ok) {
        switchu::FileLog::log("[playtime-trace] title=0x%016lX total rc=0x%X", job.title, rc);
    } else if (job.end) {
        const s64 pdmS = static_cast<s64>(stats.playtime / 1'000'000'000ULL);
        const s64 baseS = static_cast<s64>(g_baseNs / 1'000'000'000ULL);
        const s64 grewS = pdmS - baseS;
        const s64 awakeS = static_cast<s64>(job.awakeNs / 1'000'000'000ULL);
        const s64 asleepS = static_cast<s64>(job.asleepNs / 1'000'000'000ULL);
        // PDM keeps whole minutes on older firmware.
        const s64 slackS = awakeS / 10 > 120 ? awakeS / 10 : 120;
        const char* verdict =
            !haveBase ? "no-baseline" :
            asleepS < static_cast<s64>(kMinSleepS) ? "too-little-sleep-to-tell" :
            std::llabs(grewS - awakeS) <= slackS ? "sleep-not-counted" :
            grewS >= awakeS + asleepS * 8 / 10 ? "SLEEP-COUNTED" : "partial";
        switchu::FileLog::log(
            "[playtime-trace] title=0x%016lX verdict=%s pdm %llds -> %llds grew=%llds "
            "foreground awake=%llds asleep=%llds sleeps=%u",
            job.title, verdict, static_cast<long long>(haveBase ? baseS : -1),
            static_cast<long long>(pdmS), static_cast<long long>(haveBase ? grewS : -1),
            static_cast<long long>(awakeS), static_cast<long long>(asleepS), job.sleeps);
        if (job.sleeps > 0)
            logEvents(job.title);
    }
    pdmqryExit();
    g_baseTitle = ok ? job.title : 0;
    g_baseNs = stats.playtime;
}

inline void threadFunc(void*) {
    while (g_threadRunning.load()) {
        Job job;
        if (!(g_quiet && g_quiet()) && take(job)) {
            // The last reading of the same game still stands: nothing but play
            // moves it, and the last stretch ended with one.
            if (job.end || g_baseTitle != job.title) {
                if (job.end) svcSleepThread(kSettleNs);
                if (!(g_quiet && g_quiet())) run(job);
            }
            continue;
        }
        svcSleepThread(250'000'000ULL);
    }
}
} // namespace detail

// Once per main-loop pass. title is the game on screen, 0 when there is none;
// sleepPending is true from a sleep request to its wake message. No IPC here.
inline void tick(u64 title, bool sleepPending) {
    using namespace detail;
    const u64 now = armGetSystemTick();
    const u64 gapNs = armTicksToNs(now - g_lastTick);
    g_lastTick = now;
    // The wake message may be handled in the very pass that slept, so a sleep
    // still pending one pass ago counts too.
    const bool slept = (sleepPending || g_lastPending) && gapNs >= kFrozenNs;
    g_lastPending = sleepPending;
    if (!g_threadStarted) return;

    if (g_title != 0) {
        if (slept) {
            g_stretch.asleepNs += gapNs;
            ++g_stretch.sleeps;
        } else {
            g_stretch.awakeNs += gapNs;
        }
    }
    if (title == g_title) return;
    if (g_title != 0) {
        g_stretch.end = true;
        post(g_stretch);
    }
    g_title = title;
    g_stretch = {};
    g_stretch.title = title;
    if (title != 0) post(g_stretch);
}

inline void start(bool (*quiet)()) {
    using namespace detail;
    if (g_threadStarted) return;
    g_quiet = quiet;
    g_threadRunning.store(true);
    Result rc = threadCreate(&g_thread, threadFunc, nullptr, nullptr, 0x4000, 0x2D, 3);
    if (R_SUCCEEDED(rc)) {
        rc = threadStart(&g_thread);
        if (R_FAILED(rc)) threadClose(&g_thread);
    }
    if (R_FAILED(rc)) {
        g_threadRunning.store(false);
        switchu::FileLog::log("[playtime-trace] thread failed rc=0x%X", rc);
        return;
    }
    g_threadStarted = true;
}

inline void stop() {
    using namespace detail;
    if (!g_threadStarted) return;
    g_threadRunning.store(false);
    threadWaitForExit(&g_thread);
    threadClose(&g_thread);
    g_threadStarted = false;
}

} // namespace switchu::daemon::playtime_trace
