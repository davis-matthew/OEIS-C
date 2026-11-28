/*
 * A117316  Riordan array ((1-x)/(1-x-2x^2),x(1-x)/(1-x-2x^2)).
 * https://oeis.org/A117316
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = T(n-1,k) + T(n-1,k-1) + 2*T(n-2,k) - T(n-2,k-1),
 *            T(0,0)=1, T(1,0)=0, T(1,1)=1, T(n,k)=0 if k<0 or k>n;
 *            a(m)=T(r,c) with m=r*(r+1)/2+c
 * Range:     u8 n <= 45, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t c = n - r * (r + 1) / 2;

    size_t len = (size_t)r + 3;
    seq_t *p2 = mem_new(seq_t, len); /* row i-2 */
    seq_t *p1 = mem_new(seq_t, len); /* row i-1 */
    seq_t *cu = mem_new(seq_t, len);

    p2[0] = 1; /* row 0 */
    if (r == 0) {
        seq_t res = p2[c];
        mem_free(p2); mem_free(p1); mem_free(cu);
        return res;
    }
    p1[0] = 0; p1[1] = 1; /* row 1 */

    for (idx_t i = 2; i <= r; i++) {
        for (idx_t k = 0; k <= i; k++) {
            seq_t v = p1[k] + 2 * p2[k];
            if (k > 0) {
                v += p1[k - 1];
                v -= p2[k - 1];
            }
            cu[k] = v;
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }
    seq_t res = p1[c];
    mem_free(p2); mem_free(p1); mem_free(cu);
    return res;
}
