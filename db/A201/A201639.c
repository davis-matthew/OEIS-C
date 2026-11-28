/*
 * A201639  Triangle read by rows, T(n,k) for 0<=k<=n, generalizes the Motzkin
 *          lattice paths with weights of A003645.
 * https://oeis.org/A201639
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(0,0) = 1; T(n,k) = T(n-1,k-1) + 4 T(n-1,k) + 4 T(n-1,k+1) (exact mod 2^w)
 * Range:     u8 n <= 9, u16 n <= 27, u32 n <= 90, u64 n <= 299,
 *            u128 n <= 1080, big any n
 * Validated: full, pass, 9045 terms through n = 9044 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;              /* row n >= 0, k = 0..n */
    seq_t *r = mem_new(seq_t, n + 3), *s = mem_new(seq_t, n + 3);
    r[0] = 1;
    for (uint64_t i = 1; i <= n; i++) {
        for (uint64_t j = 0; j <= i; j++)
            s[j] = (j ? r[j - 1] : (seq_t)0) + (seq_t)4 * r[j] + (seq_t)4 * r[j + 1];
        s[i + 1] = 0;
        seq_t *t = r; r = s; s = t;
    }
    seq_t v = r[k];
    mem_free(r); mem_free(s);
    return v;
}
