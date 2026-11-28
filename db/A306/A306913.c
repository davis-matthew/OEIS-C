/*
 * A306913  Square array A(n,k), n >= 0, k >= 1, read by antidiagonals, where
 *          column k is the expansion of g.f. 1/((1+x)^k+x^k).
 * https://oeis.org/A306913
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   A(n,k) = (-1)^n Sum_{j=0..floor(n/k)} (-1)^(((k+1) mod 2) j) C(n+k-1, kj+k-1);
 *            antidiagonal t >= 1 lists A(t-k, k) for k = t..1
 * Range:     i8 n <= 43, i16 n <= 151, i32 n <= 559, i64 n <= 2143,
 *            i128 n <= 8383, big any n
 * Validated: full, pass, 9870 terms through n = 9869 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Pascal's triangle by additions (exact mod 2^w in fixed widths) */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t ni, int64_t ki)
{
    if (ni < 0 || ki < 0 || ki > ni) return 0;
    uint64_t n = (uint64_t)ni, k = (uint64_t)ki;
    if (n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[n * (R + 1) + k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, t = 1, cum = 0;
    while (cum + t <= N) { cum += t; t++; }
    int64_t k = (int64_t)(t - (N - cum)), n = (int64_t)t - k;
    seq_t s = 0;
    for (int64_t j = 0; k * j <= n; j++) {
        seq_t c = C(n + k - 1, k * j + k - 1);
        if (((k + 1) % 2) && (j & 1)) s -= c; else s += c;
    }
    return (n & 1) ? (seq_t)0 - s : s;
}
