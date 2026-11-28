/*
 * A065278  A065276 conjugated with A059893, inverse of A065277.
 * https://oeis.org/A065278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059893(A065276(A059893(n)))
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* A059893: reverse all bits of x except the leading one */
static seq_t A065278_rev(seq_t x) {
    if (x == 0) return (seq_t)0;
    int l = 0;
    seq_t tmp = x;
    while (tmp != 0) {
        tmp >>= 1;
        l++;
    }
    seq_t r = (seq_t)1;
    for (int i = 0; i < l - 1; i++) {
        r = (r << 1) | ((x >> i) & 1);
    }
    return r;
}

/* A065276 */
static seq_t A065278_f(seq_t m) {
    if (m == 1) return (seq_t)2;
    if (m == 3) return (seq_t)1;
    int len = 0;
    seq_t tmp = m;
    while (tmp != 0) {
        tmp >>= 1;
        len++;
    }
    seq_t second = (m >> (len - 2)) & 1;
    if (second == 0) return m * 2;
    if ((m & 1) == 0) return m >> 1;
    return m - ((seq_t)1 << (len - 2));
}

seq_t a(idx_t n) {
    seq_t m = A065278_rev((seq_t)n);
    seq_t v = A065278_f(m);
    return A065278_rev(v);
}
