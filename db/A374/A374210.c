/*
 * A374210  Partial sums of A059339.
 * https://oeis.org/A374210
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A059339(k), where A059339(k) = #{(x,y):
 *            x+y=k, 1<=x<=y<k, bigomega(k)=bigomega(x)+bigomega(y)} (sieve +
 *            direct count, prefix sums)
 * Range:     u8 n <= 95, u16 n <= 1789, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static uint8_t *A374210_om = NULL;
static size_t A374210_cap = 0;
static seq_t *A374210_pre = NULL;
static size_t A374210_pre_cap = 0;
static size_t A374210_done = 0;

static void A374210_grow(size_t n)
{
    if (n + 1 > A374210_cap) {
        size_t nc = A374210_cap * 2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 1024) nc = 1024;
        uint32_t *spf = (uint32_t *)calloc(nc, sizeof(uint32_t));
        uint8_t *om = (uint8_t *)malloc(nc);
        if (!spf || !om) exit(EXIT_FAILURE);
        for (size_t i = 2; i < nc; ++i) {
            if (spf[i] == 0) {
                for (size_t j = i; j < nc; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
            }
        }
        om[0] = 0;
        om[1] = 0;
        for (size_t i = 2; i < nc; ++i) om[i] = (uint8_t)(om[i / spf[i]] + 1);
        free(spf);
        free(A374210_om);
        A374210_om = om;
        A374210_cap = nc;
    }
    if (n + 1 > A374210_pre_cap) {
        size_t nc = A374210_pre_cap * 2;
        if (nc < n + 1) nc = n + 1;
        if (nc < 1024) nc = 1024;
        A374210_pre = mem_resize(seq_t, A374210_pre, nc);
        if (!A374210_pre) exit(EXIT_FAILURE);
        A374210_pre_cap = nc;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    A374210_grow(N);
    if (A374210_done == 0) {
        A374210_pre[0] = (seq_t)0;
        A374210_done = 0;
    }
    for (size_t m = A374210_done + 1; m <= N; ++m) {
        uint32_t cnt = 0;
        unsigned w = A374210_om[m];
        size_t half = m / 2;
        for (size_t x = 1; x <= half; ++x)
            if (w == (unsigned)A374210_om[x] + (unsigned)A374210_om[m - x]) ++cnt;
        A374210_pre[m] = A374210_pre[m - 1] + (seq_t)cnt;
        A374210_done = m;
    }
    return A374210_pre[N];
}
