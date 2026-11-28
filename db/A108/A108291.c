/*
 * A108291  Triangle, read by rows, resulting from the matrix product of
 *          triangle A108267 with Pascal's triangle (A007318).
 * https://oeis.org/A108291
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n,k) = Sum_{j=k..n} A108267(n,j)*binomial(j,k), where
 *            A108267(n,j) = Sum_{i=0..j}
 *            (-1)^i*binomial(n+1,i)*binomial(n+(n+1)*(j-i),n); a(m) is T(r,k)
 *            with m = r*(r+1)/2 + k
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 39 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;

    /* row r of A108267 */
    seq_t *t = mem_new(seq_t, (size_t)r + 1);
    for (idx_t j = 0; j <= r; j++) {
        seq_t pos = 0, neg = 0;
        for (idx_t i = 0; i <= j; i++) {
            seq_t term = binomial(r + 1, i) * binomial(r + (r + 1) * (j - i), r);
            if (i & 1)
                neg += term;
            else
                pos += term;
        }
        t[j] = pos - neg;
    }

    seq_t res = 0;
    for (idx_t j = k; j <= r; j++)
        res += t[j] * binomial(j, k);

    mem_free(t);
    return res;
}
