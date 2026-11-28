/*
 * A176467  A symmetrical triangle:q=2;c(n,q)=Product[1 - q^i, {i, 1,
 *          n}];t(n,m,q)=A060187(n,m)-c(n,q)/(c(m,q)*c(n-m,q))+1.
 * https://oeis.org/A176467
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   a(n,m) = T(n+1,m+1) - [n choose m]_2 + 1, where T = A060187
 *            (Eulerian numbers of type B, T(i,j) = (2i-2j+1)*T(i-1,j-1) +
 *            (2j-1)*T(i-1,j), T(1,1)=1) and [n choose m]_2 is the Gaussian
 *            binomial at q=2 ([n,m] = [n-1,m-1] + 2^m [n-1,m]); the triangle
 *            is read by rows, row n having n+1 entries
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* find row r with r(r+1)/2 <= n < (r+1)(r+2)/2 */
    idx_t r = 0;
    while ((unsigned __int128)(r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t m = n - (idx_t)((unsigned __int128)r * (r + 1) / 2);

    size_t sz = (size_t)r + 3;
    seq_t *B = mem_new(seq_t, sz);
    seq_t *G = mem_new(seq_t, sz);
    seq_t *pw = mem_new(seq_t, sz);

    pw[0] = 1;
    for (size_t i = 1; i < sz; ++i) pw[i] = pw[i - 1] * 2;

    /* Eulerian type B rows 1..r+1 (1-indexed j) */
    B[1] = 1;
    for (idx_t i = 2; i <= r + 1; ++i) {
        for (idx_t j = i; j >= 1; --j) {
            seq_t v = ((seq_t)(2 * i - 2 * j + 1)) * B[j - 1]
                    + ((seq_t)(2 * j - 1)) * B[j];
            B[j] = v;
        }
    }

    /* Gaussian binomial row r at q=2 */
    G[0] = 1;
    for (idx_t i = 1; i <= r; ++i) {
        for (idx_t j = i; j >= 1; --j) {
            G[j] = G[j - 1] + pw[j] * G[j];
        }
    }

    seq_t res = B[m + 1] + 1 - G[m];

    mem_free(B);
    mem_free(G);
    mem_free(pw);
    return res;
}
