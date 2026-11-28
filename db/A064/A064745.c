/*
 * A064745  Inverse permutation to A064736.
 * https://oeis.org/A064745
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   inverse of A064736, found by simulating it: A064736(1)=1,
 *            A064736(2)=2, A064736(2k+2) = smallest unused number,
 *            A064736(2k+1) = A064736(2k)*A064736(2k+2). a(m) is the position
 *            where m appears
 * Range:     u8 n <= 136, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)2;
    uint64_t *e = (uint64_t *)malloc((size_t)(n + 3) * sizeof(uint64_t));
    idx_t k = 1, j = 1, c = 2;
    seq_t res = 0;
    e[1] = 2; /* e[k] = A064736(2k) */
    for (;;) {
        c++;
        if (j + 1 <= k && e[j] * e[j + 1] == c) {
            if (c == n) { res = (seq_t)2 * (seq_t)j + 1; break; }
            j++;
        } else {
            k++;
            e[k] = c;
            if (c == n) { res = (seq_t)2 * (seq_t)k; break; }
        }
    }
    free(e);
    return res;
}
