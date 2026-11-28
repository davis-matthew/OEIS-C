/*
 * A273988  The number of slim, rectangular lattices of length n>=2.
 * https://oeis.org/A273988
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1/2*( A273596(n) + Sum_{k=1..floor(n/2)}
 *            binomial(n-k-1,k-1)*A000085(n-2k) ), with A273596(n) =
 *            (n-2)*A273596(n-1) + A273596(n-2) + 2, A273596(2)=1,
 *            A273596(3)=3, and A000085(n) = A000085(n-1) +
 *            (n-1)*A000085(n-2), A000085(0)=A000085(1)=1
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 14, u64 n <= 22, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 399 terms through n = 400 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A273596_a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if (n == 3) return (seq_t)3;
    seq_t p2 = 1, p1 = 3, c = 3;
    for (idx_t i = 4; i <= n; ++i) {
        c = (seq_t)(i - 2) * p1 + p2 + 2;
        p2 = p1;
        p1 = c;
    }
    return p1;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *inv = mem_new(seq_t, N + 2);
    seq_t *row = mem_new(seq_t, N + 3);
    inv[0] = 1;
    inv[1] = 1;
    for (size_t i = 2; i <= N; i++)
        inv[i] = inv[i - 1] + (seq_t)(i - 1) * inv[i - 2];

    seq_t S = 0;
    row[0] = 1;
    for (size_t r = 0; r + 2 <= N; r++) {
        /* row holds C(r, *) */
        size_t k = N - 1 - r;
        if (k >= 1 && 2 * k <= N)
            S += row[k - 1] * inv[N - 2 * k];
        for (size_t j = r + 1; j >= 1; j--)
            row[j] += row[j - 1];
    }
    seq_t A = A273596_a(n);
    seq_t res = (A + S) / 2;
    mem_free(inv);
    mem_free(row);
    return res;
}
