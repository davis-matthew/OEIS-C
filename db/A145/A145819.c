/*
 * A145819  Union of A145812 and A145818 with double repetition of 1, so that
 *          a(1)=1, a(2)=1.
 * https://oeis.org/A145819
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=a(2)=1; for n>=3, a(n) is the (n-1)-th term of the sorted
 *            union of A145812 and A145818, which is the odd numbers whose set
 *            bits above bit 0 all lie on odd positions or all lie on even
 *            positions. Computed by grouping on the top bit
 * Range:     u8 n <= 24, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n <= 2) return (seq_t)1;
    idx_t m = n - 3;           /* 0-based index among terms >= 3 */
    unsigned p = 1;
    for (;;) {
        idx_t cnt = ((idx_t)1) << ((p + 1) / 2 - 1);
        if (m < cnt) break;
        m -= cnt;
        p++;
    }
    seq_t r = (seq_t)1 + (((seq_t)1) << p);
    unsigned q = (p & 1) ? 1 : 2;
    while (m) {
        if (m & 1) r += ((seq_t)1) << q;
        m >>= 1;
        q += 2;
    }
    return r;
}
