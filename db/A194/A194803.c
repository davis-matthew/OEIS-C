/*
 * A194803  Number of parts that are visible in one of the three views of the
 *          modular table of partitions version "Tree" with n sections.
 * https://oeis.org/A194803
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + A138135(n-1) + A138135(n) for n >= 2; a(0) = 0, a(1)
 *            = 1. A138135(m) = tau(m) - tau(m-1) + Sum_{k>=1} (-1)^(k+1) *
 *            (A138135(m-k(3k-1)/2) + A138135(m-k(3k+1)/2)), with A138135(0) =
 *            0, A138135(1) = 0
 * Range:     u8 n <= 14, u16 n <= 38, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *c194803_v = NULL;
static size_t c194803_max = 0;
static int c194803_init = 0;

static void c194803_ensure(size_t max)
{
    if (c194803_init && max <= c194803_max) return;
    if (max < 64) max = 64;
    if (c194803_init && max < 2 * c194803_max) max = 2 * c194803_max;

    unsigned int *tau = (unsigned int *)malloc((max + 1) * sizeof(unsigned int));
    if (!tau) abort();
    for (size_t i = 0; i <= max; ++i) tau[i] = 0;
    for (size_t i = 1; i <= max; ++i)
        for (size_t j = i; j <= max; j += i) ++tau[j];

    seq_t *v = mem_new(seq_t, max + 1);
    if (!v) abort();
    v[0] = (seq_t)0;
    for (size_t m = 1; m <= max; ++m) {
        long long t = (m >= 2) ? (long long)tau[m] - (long long)tau[m - 1] : 0;
        seq_t acc = (seq_t)0;
        if (t >= 0) acc += (seq_t)t; else acc -= (seq_t)(-t);
        for (size_t k = 1; ; ++k) {
            size_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            size_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                acc += v[m - g1];
                if (g2 <= m) acc += v[m - g2];
            } else {
                acc -= v[m - g1];
                if (g2 <= m) acc -= v[m - g2];
            }
        }
        v[m] = acc;
    }
    free(tau);
    if (c194803_v) mem_free(c194803_v);
    c194803_v = v;
    c194803_max = max;
    c194803_init = 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    c194803_ensure((size_t)n);
    return (seq_t)n + c194803_v[n - 1] + c194803_v[n];
}
