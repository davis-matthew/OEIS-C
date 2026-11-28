/*
 * A115830  Sequence A115829 in binary.
 * https://oeis.org/A115830
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007088(A115829(n)); A115829 = integers i with (10*i &
 *            11*i) == 0, found by search
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 15, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static idx_t *tbl = NULL;
    static size_t cap = 0, sz = 0;
    static idx_t next = 0;
    size_t t = (size_t)n;

    while (sz <= t) {
        if (sz >= cap) {
            cap = cap ? cap * 2 : 64;
            tbl = (idx_t *)realloc(tbl, cap * sizeof(idx_t));
        }
        for (;; next++) {
            idx_t x = next * 10, y = next * 11;
            if ((x & y) == 0) {
                tbl[sz++] = next;
                next++;
                break;
            }
        }
    }

    idx_t i = tbl[t];
    seq_t result = 0, p = 1;
    while (i > 0) {
        if (i & 1) result += p;
        i >>= 1;
        if (i > 0) p *= 10;
    }
    return result;
}
