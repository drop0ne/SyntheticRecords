#ifndef SYNTH_DRIVER
#define SYNTH_DRIVER
#include <stdint.h>
#include <stdio.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
static int row(uint32_t seed, uint32_t index);

static int parse(const char *p, uint32_t *result)
{
    if (!*p || (*p == '0' && p[1])) return 0;
    uint64_t val = 0;
    for (; *p; ++p) {
        if (*p < '0' || *p > '9') return 0;
        val = val * 10 + (unsigned)(*p - '0');
        if (val > UINT32_MAX) return 0;
    }
    *result = (uint32_t)val;
    return 1;
}

int main(int argc, char **argv)
{
    uint32_t n = 0, seed = 0, start = 0;
    if (argc < 2 || argc > 4 || !parse(argv[1], &n) || n > 1000000 ||
        (argc >= 3 && !parse(argv[2], &seed)) ||
        (argc == 4 && !parse(argv[3], &start)) ||
        (n && n - 1 > UINT32_MAX - start)) {
        fputs("Usage: synthetic COUNT [SEED [START]]\n", stderr);
        return 2;
    }
#ifdef _WIN32
    if (_setmode(_fileno(stdout), _O_BINARY) < 0) return 1;
#endif
    for (uint32_t i = 0; i < n; ++i)
        if (row(seed, start + i)) {
            fputs("allocation or write failure\n", stderr);
            return 1;
        }
    if (fflush(stdout)) { perror("stdout"); return 1; }
    return 0;
}
#endif
