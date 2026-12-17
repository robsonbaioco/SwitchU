#pragma once

#include <cstdint>
#include <optional>

namespace switchu::services {

// Asks NIFM whether the console is online, off the caller's thread.
//
// The answer normally takes microseconds, but NIFM can sit on the request: a
// console log (2.16.2) has the menu frozen for 24 and 27 s in this one call
// right after boot, while the daemon was blocked on NIFM too. It gets a thread
// of its own rather than a pool worker, because the pool has two, shares them
// with the icon streamer and is drained before a game launches.
class NetworkProbe {
public:
    struct Result {
        bool connected = false;
        std::uint64_t elapsedMs = 0;
    };

    // Starts a query unless one is still in flight. Main thread only.
    static void request();

    // The finished query's answer, once. nullopt while none is waiting.
    // Main thread only.
    static std::optional<Result> take();

    // Waits briefly for a query in flight, then leaves it behind: the process
    // is exiting, and a blocked NIFM must not hold up the game being launched.
    static void cleanup();
};

} // namespace switchu::services
