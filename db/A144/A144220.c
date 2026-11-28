/*
 * A144220  Triangle read by rows, A118433 (the self-inverse triangle) *
 *          A000012^(-1).
 * https://oeis.org/A144220
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = H(n,k) - H(n,k+1), H(n,k) =
 *            C(n,k)*(-1)^(floor((n+1)/2)-floor(k/2)+n-k), H(n,n+1)=0;
 *            (A118433 * A000012^(-1)) read by rows
 * Range:     i8 n <= 37, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A144220_binom(idx_t N, idx_t K)
{
    if (K > N) return 0;
    if (K > N - K) K = N - K;
    seq_t res = 1;
    for (idx_t i = 1; i <= K; ++i) {
        res = res * (seq_t)(N - K + i);
        res = res / (seq_t)i;
    }
    return res;
}

static seq_t A144220_H(idx_t r, idx_t k)
{
    if (k > r) return 0;
    seq_t c = A144220_binom(r, k);
    idx_t par = (((r + 1) >> 1) ^ (k >> 1) ^ r ^ k) & 1U;
    return par ? -c : c;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t k = n - r * (r + 1) / 2;
    return A144220_H(r, k) - A144220_H(r, k + 1);
}
