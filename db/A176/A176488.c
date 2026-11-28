/*
 * A176488  Triangle T(n,k) = A008292(n+1,k+1) + A176487(n,k) - 1, 0<=k<=n.
 * https://oeis.org/A176488
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(n) = binomial(r,k) + 2*Eulerian(r+1,k) - 2, where r =
 *            floor((sqrt(8n+1)-1)/2), k = n - r(r+1)/2; Eulerian(m,k) =
 *            (m-k)*Eulerian(m-1,k-1) + (k+1)*Eulerian(m-1,k), Eulerian(m,0) =
 *            1
 * Range:     u8 n <= 16, u16 n <= 38, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 51 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((unsigned __int128)(r + 1) * (r + 2) / 2 <= n)
        ++r;
    idx_t k = n - (idx_t)((unsigned __int128)r * (r + 1) / 2);

    idx_t target = r + 1;
    seq_t *e = mem_new(seq_t, (target + 1));
    e[0] = 1;
    for (idx_t m = 1; m <= target; ++m) {
        for (idx_t j = m - 1; j >= 1; --j) {
            e[j] = (seq_t)(m - j) * e[j - 1] + (seq_t)(j + 1) * e[j];
        }
        e[m] = 0;
    }
    seq_t eul = e[k];
    mem_free(e);

    seq_t bin = binomial(r, k);
    return bin + eul + eul - 2;
}
