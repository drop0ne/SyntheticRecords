#ifndef SYNTHETIC_H
#define SYNTHETIC_H
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SYNTHETIC_CAP 64
/* One ASCII record without LF. Return payload length, or 0 for a short
   buffer or invalid pointer. The output includes a trailing NUL on success. */
static inline size_t synthetic_record(uint32_t seed, uint32_t index, char *out, size_t cap)
{
    static const char *const terms[4][8] = {
        {"red","amber","blue","green","silver","gray","white","gold"},
        {"fox","deer","owl","hawk","hare","otter","bear","wolf"},
        {"visits","crosses","leaves","sees","finds","enters","nears","explores"},
        {"lake","hill","grove","field","river","valley","forest","meadow"}
    };
    if (!out || cap < SYNTHETIC_CAP) return 0;
    uint32_t x = (uint32_t)(seed + UINT32_C(2654435761) * index);
    size_t used = 0;
    for (unsigned i = 0; i < 4; ++i) {
        x = (uint32_t)(UINT32_C(1664525) * x + UINT32_C(1013904223));
        const char *s = terms[i][x >> 29];
        size_t n = strlen(s);
        memcpy(out + used, s, n);
        used += n;
        out[used++] = i == 3 ? '.' : ' ';
    }
    out[used] = '\0';
    return used;
}
#endif
