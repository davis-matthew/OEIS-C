/*
 * A294812  Let b(n) be the number of permutations {c_1..c_n} of {1..n} for
 *          which c_1 - c_2 + ... + (-1)^(n-1)*c_n are pentagonal numbers
 *          (A000326). Then a(n) = b(n)/A010551(n).
 * https://oeis.org/A294812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of ceil(n/2)-subsets of {1..n} whose sum s gives
 *            2*s - n*(n+1)/2 = a pentagonal number m*(3*m-1)/2 (m >= 0); the
 *            subset-sum counts are the coefficients of the Gaussian binomial
 *            [n, ceil(n/2)]_q, built as prod_{i=1..k} (1 - q^(n-k+i)) / (1 -
 *            q^i)
 * Range:     u8 n <= 13, u16 n <= 22, u32 n <= 39, u64 n <= 72, u128 n <= 137,
 *            big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    long long N = (long long)n;
    long long k = (N + 1) / 2;          /* number of '+' positions */
    long long r = N - k;
    long long D = k * r;                /* degree of Gaussian binomial */
    long long T = N * (N + 1) / 2;
    long long base = k * (k + 1) / 2;   /* minimal subset sum */

    seq_t *c = mem_new(seq_t, (size_t)(D + 1));
    c[0] = 1;

    for (long long i = 1; i <= k; i++) {
        /* divide by (1 - q^i) (truncated at degree D) */
        for (long long s = i; s <= D; s++)
            c[s] += c[s - i];
        /* multiply by (1 - q^(r+i)); results are true coefficients, >= 0 */
        long long e = r + i;
        for (long long s = D; s >= e; s--)
            c[s] -= c[s - e];
    }

    seq_t result = 0;
    long long maxAlt = 2 * (base + D) - T;
    for (long long m = 0;; m++) {
        long long p = m * (3 * m - 1) / 2;
        if (p > maxAlt) break;
        if (((T + p) & 1) == 0) {
            long long s = (T + p) / 2;
            long long t = s - base;
            if (t >= 0 && t <= D)
                result += c[t];
        }
    }

    mem_free(c);
    return result;
}
