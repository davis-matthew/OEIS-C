/*
 * A031029  Position of n-th 1 in A031027.
 * https://oeis.org/A031029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A031027, the base-7 digits of
 *            F(2), F(3), F(4), ... written one after another. The code finds
 *            it by scanning the digits
 * Range:     u8 n <= 6, u16 n <= 19, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    seq_t fp = 1;   /* F1 */
    seq_t fc = 1;   /* F2 */
    idx_t cum = 0;  /* digits consumed so far */
    idx_t cnt = 0;  /* ones seen so far */

    while (1) {
        seq_t tmp = fc;
        size_t len = 0;
        while (tmp > 0) {
            tmp = tmp / 7;
            len++;
        }

        unsigned char *d = (unsigned char *)malloc(len ? len : 1);
        seq_t cur = fc;
        for (size_t i = len; i > 0; --i) {
            d[i - 1] = (unsigned char)(long long)(cur % 7);
            cur = cur / 7;
        }

        for (size_t i = 0; i < len; ++i) {
            if (d[i] == 1) {
                cnt++;
                if (cnt == n) {
                    free(d);
                    return (seq_t)(cum + (idx_t)i + 1);
                }
            }
        }
        free(d);
        cum += (idx_t)len;

        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
}
