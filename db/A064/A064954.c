/*
 * A064954  Positions of powers of 2 in A064413.
 * https://oeis.org/A064954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of 2^(n-1) in the EKG sequence A064413 (a(1)=1,
 *            a(2)=2, a(m)=smallest unused number sharing a factor with
 *            a(m-1)); computed by direct simulation with a sieve and
 *            per-prime pointers
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 24, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t g_pos[64];
static bool g_known[64];

static bool run_ekg(unsigned k, uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *ptr = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *primes = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)(L / 2 + 16));
    if (!spf || !ptr || !used || !primes) exit(1);
    size_t pc = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) { spf[i] = (uint32_t)i; primes[pc++] = (uint32_t)i; }
        for (size_t j = 0; j < pc; ++j) {
            uint64_t p = primes[j];
            uint64_t m = i * p;
            if (p > spf[i] || m > L) break;
            spf[m] = (uint32_t)p;
        }
    }
    for (int j = 0; j < 64; ++j) g_known[j] = false;
    used[1] = 1; used[2] = 1;
    g_pos[0] = 1; g_known[0] = true;
    g_pos[1] = 2; g_known[1] = true;
    uint64_t cur = 2, idx = 2;
    bool ok = true;
    while (!g_known[k]) {
        uint64_t x = cur, best = 0;
        while (x > 1) {
            uint32_t p = spf[x];
            while (x % p == 0) x /= p;
            uint64_t c = ptr[p] ? ptr[p] : p;
            while (c <= L && used[c]) c += p;
            if (c > L) { ok = false; break; }
            ptr[p] = (uint32_t)c;
            if (best == 0 || c < best) best = c;
        }
        if (!ok) break;
        used[best] = 1;
        ++idx;
        cur = best;
        if ((best & (best - 1)) == 0) {
            unsigned e = 0;
            while (((uint64_t)1 << e) < best) ++e;
            g_pos[e] = idx; g_known[e] = true;
        }
    }
    free(spf); free(ptr); free(used); free(primes);
    return ok;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    unsigned k = (unsigned)(n - 1);
    if (k > 40) return (seq_t)0;
    if (!g_known[k]) {
        uint64_t L = ((uint64_t)1 << k) * 2 + 64;
        while (!run_ekg(k, L)) L *= 2;
    }
    return (seq_t)g_pos[k];
}
