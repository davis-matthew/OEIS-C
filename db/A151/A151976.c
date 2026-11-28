/*
 * A151976  Minimal recursive sequence beginning with 5 similar to N with
 *          respect to property of integer to be or not to be in A079523.
 * https://oeis.org/A151976
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=5; a(n+1) = min{m > a(n) : [m in A079523] = [n+1 in
 *            A079523]}; computed by direct search
 * Range:     u8 n <= 29, u16 n <= 29, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A079523_in(idx_t x) {
    idx_t c = 0;
    while (x & 1) {
        ++c;
        x >>= 1;
    }
    return (int)(c & 1);
}

seq_t a(idx_t n) {
    idx_t m = 5;
    for (idx_t k = 2; k <= n; ++k) {
        int t = A079523_in(k);
        ++m;
        while (A079523_in(m) != t) ++m;
    }
    return (seq_t)m;
}
