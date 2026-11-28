/*
 * A181663  a(n) = A105801(n) mod 2.
 * https://oeis.org/A181663
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A105801(n) mod 2, where A105801: b(1)=1, b(2)=2; for n>2,
 *            f = b(n-1)+b(n-2); b(n) = 3*f+1 if f odd, else f/2. The parity
 *            of b(n) depends on every bit of earlier terms because of the
 *            halving step, so b(n) is computed exactly with a small
 *            multi-limb integer that does not depend on the width...
 * Range:     u8 n <= 3000, u16 n <= 3000, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)0;

    /* Each step grows the value by at most about log2(6) < 3 bits. */
    size_t L = (size_t)((n * 3) / 32 + 4);
    uint32_t *p2 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *p1 = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *c  = (uint32_t *)calloc(L, sizeof(uint32_t));
    if (!p2 || !p1 || !c) { free(p2); free(p1); free(c); return (seq_t)0; }

    p2[0] = 1u;   /* b(1) */
    p1[0] = 2u;   /* b(2) */
    size_t len = 1;

    for (idx_t i = 3; i <= n; ++i) {
        /* c = p1 + p2 */
        uint64_t carry = 0;
        for (size_t k = 0; k < len; ++k) {
            uint64_t s = (uint64_t)p1[k] + (uint64_t)p2[k] + carry;
            c[k] = (uint32_t)s;
            carry = s >> 32;
        }
        if (carry) { c[len] = (uint32_t)carry; ++len; }

        if (c[0] & 1u) {
            /* c = 3*c + 1 */
            uint64_t cr = 1;
            for (size_t k = 0; k < len; ++k) {
                uint64_t s = (uint64_t)c[k] * 3u + cr;
                c[k] = (uint32_t)s;
                cr = s >> 32;
            }
            if (cr) { c[len] = (uint32_t)cr; ++len; }
        } else {
            /* c = c / 2 */
            for (size_t k = 0; k < len; ++k) {
                uint32_t hi = (k + 1 < len) ? c[k + 1] : 0u;
                c[k] = (c[k] >> 1) | (hi << 31);
            }
        }

        uint32_t *t = p2;
        p2 = p1;
        p1 = c;
        c = t;
    }

    seq_t r = (seq_t)(p1[0] & 1u);
    free(p2); free(p1); free(c);
    return r;
}
