#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
inline void qsStartupTiming(const char *phase) {
    const char *enabled = std::getenv("LUMEN_QS_STARTUP_TIMING");
    if (!enabled || std::strcmp(enabled, "1") != 0) return;
    timespec now{};
    if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return;
    std::fprintf(stderr, "lumen-qs-startup phase=%s monotonic_us=%llu\n", phase,
        static_cast<unsigned long long>(now.tv_sec) * 1000000ULL + now.tv_nsec / 1000ULL);
}
