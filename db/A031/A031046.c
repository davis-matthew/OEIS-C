/*
 * A031046  Position of n-th 0 in A031045.
 * https://oeis.org/A031046
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index (offset 0) of the n-th 0 in A031045, i.e. the
 *            concatenation of base-8 digits of r = 0,1,2,... each written
 *            least-significant digit first; found by a direct scan over rows
 * Range:     u8 n <= 22, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031046_scan(idx_t n)
{
    idx_t cnt = 0;
    idx_t pos = 0;
    idx_t r = 0;
    for (;;) {
        if (r == 0) {
            cnt++;
            if (cnt == n) return (seq_t)pos;
            pos++;
        } else {
            idx_t t = r;
            idx_t k = 0;
            while (t > 0) {
                if (t % 8 == 0) {
                    cnt++;
                    if (cnt == n) return (seq_t)(pos + k);
                }
                t /= 8;
                k++;
            }
            pos += k;
        }
        r++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return A031046_scan(n);
}
