/*
 * A123583  Triangle read by rows: T(n, k) is the coefficient of x^k in the
 *          polynomial 1 - T_n(x)^2, where T_n(x) is the n-th Chebyshev
 *          polynomial of the first kind.
 * https://oeis.org/A123583
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabf, sign
 * Formula:   1 - T_r(x)^2 = (1 - T_2r(x))/2: row r lists x^0..x^2r; with m = 2r and k = m - 2j > 0,
 *            the coefficient is -(-1)^j (C(m-j,j) + C(m-j-1,j-1)) 2^(k-2); x^0: (1 - (-1)^r)/2
 * Range:     i8 n <= 21, i16 n <= 71, i32 n <= 213, i64 n <= 762,
 *            i128 n <= 2499, big any n
 * Validated: full, pass, 2500 terms through n = 2499 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* m/(m-j) C(m-j,j) = C(m-j,j) + C(m-j-1,j-1): Pascal's triangle by additions,
   powers of 2 by products, so exact mod 2^w in fixed widths */
static seq_t *PC = NULL;
static uint64_t R = 0;

static seq_t C(int64_t n, int64_t k)
{
    if (n < 0 || k < 0 || k > n) return 0;
    if ((uint64_t)n > R || !PC) {
        uint64_t NR = R ? R : 64;
        while (NR < (uint64_t)n) NR *= 2;
        mem_free(PC);
        PC = mem_new(seq_t, (NR + 1) * (NR + 1));
        for (uint64_t i = 0; i <= NR; i++) {
            PC[i * (NR + 1)] = 1;
            for (uint64_t j = 1; j <= i; j++) PC[i * (NR + 1) + j] = PC[(i - 1) * (NR + 1) + j - 1] + (j < i ? PC[(i - 1) * (NR + 1) + j] : (seq_t)0);
        }
        R = NR;
    }
    return PC[(uint64_t)n * (R + 1) + (uint64_t)k];
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, r = 0;
    while ((r + 1) * (r + 1) <= N) r++;
    uint64_t k = N - r * r, m = 2 * r;
    if (k & 1) return 0;
    if (k == 0) return (seq_t)((r & 1) ? 1 : 0);
    int64_t j = (int64_t)((m - k) / 2);
    seq_t c = C((int64_t)m - j, j) + C((int64_t)m - j - 1, j - 1);
    for (uint64_t i = 2; i < k; i++) c *= (seq_t)2;
    return (j & 1) ? c : (seq_t)0 - c;
}
