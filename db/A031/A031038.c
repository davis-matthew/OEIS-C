/*
 * A031038  Position of n-th 2 in A031035.
 * https://oeis.org/A031038
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 2 in A031035 (octal
 *            Champernowne digits); computed by scanning the octal digits of
 *            1, 2, 3, ... and counting 2s
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static unsigned A031035_a(idx_t n);

static unsigned A031035_digit_unused(void) { return 0; }

seq_t a(idx_t n)
{
    idx_t pos = 0;
    idx_t count = 0;
    idx_t k;
    for (k = 1;; ++k) {
        unsigned char d[24];
        int len = 0;
        idx_t t = k;
        int i;
        while (t > 0) {
            d[len++] = (unsigned char)(t & 7);
            t >>= 3;
        }
        for (i = len - 1; i >= 0; --i) {
            ++pos;
            if (d[i] == 2) {
                ++count;
                if (count == n)
                    return (seq_t)pos;
            }
        }
    }
}

static unsigned A031035_a(idx_t n) { (void)n; return A031035_digit_unused(); }
