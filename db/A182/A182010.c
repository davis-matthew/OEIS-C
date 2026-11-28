/*
 * A182010  Number of potential group developed cocyclic Hadamard matrices
 *          over Z_{(2*n+1)^2} X Z^2_2.
 * https://oeis.org/A182010
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 8*A109901(2*n+1)^4, where A109901(m) = binomial(m^2,
 *            m*(m+1)/2)
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 1, u64 n <= 1, u128 n <= 2,
 *            big any n
 * Validated: full, pass, 14 terms through n = 13 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/gcd.h"

static seq_t A109901_a(idx_t n)
{
    idx_t N = n * n;
    idx_t K = n * (n + 1) / 2;

    if (K > N - K)
        K = N - K;

    idx_t M = N - K;
    seq_t res = 1;

    for (idx_t i = 1; i <= K; ++i) {
        seq_t num = (seq_t)(M + i);
        seq_t den = (seq_t)i;

        seq_t g1 = gcd(num, den);
        num /= g1;
        den /= g1;

        seq_t g2 = gcd(res, den);
        res /= g2;
        den /= g2;

        res = res * num;
    }

    return res;
}

seq_t a(idx_t n)
{
    seq_t b = A109901_a(2 * n + 1);
    seq_t b2 = b * b;
    return (seq_t)8 * b2 * b2;
}
