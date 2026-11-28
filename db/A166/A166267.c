/*
 * A166267  Number of 1's in the binary representation of A000129(n).
 * https://oeis.org/A166267
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A000120(A000129(n)), where A000129(n) = 2*A000129(n-1) +
 *            A000129(n-2), A000129(0) = 0, A000129(1) = 1; the Pell number is
 *            computed exactly in 32-bit limbs and its 1 bits are counted
 * Range:     u8 n <= 383, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    /* Pell(n) < 2.415^n < 4^n, so at most 2n bits suffice */
    size_t limbs = (size_t)(n / 16) + 2;
    uint32_t *x = (uint32_t *)malloc(limbs * sizeof(uint32_t));
    uint32_t *y = (uint32_t *)malloc(limbs * sizeof(uint32_t));
    uint32_t *tmp;
    size_t used = 1, k;
    idx_t i;
    uint64_t cnt = 0;

    for (k = 0; k < limbs; k++) { x[k] = 0; y[k] = 0; }
    y[0] = 1; /* x = Pell(0) = 0, y = Pell(1) = 1 */

    for (i = 0; i < n; i++) {
        /* new y = 2*y + x stored into x; then swap so x = old y */
        uint64_t carry = 0;
        for (k = 0; k < used; k++) {
            uint64_t s = 2 * (uint64_t)y[k] + (uint64_t)x[k] + carry;
            x[k] = (uint32_t)s;
            carry = s >> 32;
        }
        if (carry && used < limbs) {
            x[used] = (uint32_t)carry;
            used++;
        }
        tmp = x; x = y; y = tmp;
    }

    for (k = 0; k < used; k++) {
        uint32_t v = x[k];
        while (v) {
            v &= v - 1;
            cnt++;
        }
    }

    free(x);
    free(y);
    return (seq_t)cnt;
}
