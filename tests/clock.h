#pragma once

#include <time.h>
#include <jw/compiler.h>

static struct timespec g_clock_start = {}, g_clock_end = {};

#define JW_CLOCK_START() \
    clock_gettime(CLOCK_MONOTONIC, &g_clock_start)

#define JW_CLOCK_END() \
    clock_gettime(CLOCK_MONOTONIC, &g_clock_end)

static inline JW_ALWAYS_INLINE
double jw_clock_elapsed_seconds() JW_NOEXCEPT {
    return
        (g_clock_end.tv_sec - g_clock_start.tv_sec) +
        (g_clock_end.tv_nsec - g_clock_start.tv_nsec) * 1e-9;
}