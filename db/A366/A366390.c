/*
 * A366390  Dirichlet inverse of A366389.
 * https://oeis.org/A366390
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A366389(n/d) * a(d); computed
 *            by a divisor sieve up to n
 * Range:     i8 n <= 43, i16 n <= 1143, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big n <= 16319
 * Validated: full, timeout, 16319 terms through n = 16319 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A366389_rev(idx_t n)
{
    unsigned tz = 0;
    idx_t m = n;
    while ((m & 1) == 0) { m >>= 1; ++tz; }
    seq_t rev = 0;
    while (m) {
        rev = (rev << 1) | (seq_t)(m & 1);
        m >>= 1;
    }
    return rev << tz;
}

static seq_t A366389_a(idx_t n)
{
    if (n == 0) return 0;
    seq_t r = A366389_rev(n);
    unsigned rm = (unsigned)(r % 3);
    unsigned nm = (unsigned)(n % 3);
    if (rm == nm) return r;
    seq_t t = r;
    int v = 0;
    while ((t & 1) == 0) { t >>= 1; ++v; }
    if ((v & 1) == 0) return r * 2;
    return r >> 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t N = (size_t)n;
    seq_t *b = mem_new(seq_t, N + 1);
    seq_t *acc = mem_new(seq_t, N + 1);
    seq_t *res = mem_new(seq_t, N + 1);
    for (size_t k = 1; k <= N; k++) b[k] = A366389_a((idx_t)k);
    for (size_t d = 1; d <= N; d++) {
        if (d == 1) res[d] = 1;
        else res[d] = -acc[d];
        if (res[d] == 0) continue;
        for (size_t m = 2 * d, q = 2; m <= N; m += d, q++)
            acc[m] += b[q] * res[d];
    }
    seq_t ans = res[N];
    mem_free(b);
    mem_free(acc);
    mem_free(res);
    return ans;
}
