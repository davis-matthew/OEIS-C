/*
 * A030593  Position of n-th 4 in A030588.
 * https://oeis.org/A030593
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of the
 *            base-6 representations of the odd numbers 1,3,5,... (A030588);
 *            computed by a linear scan
 * Range:     u8 n <= 33, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t cum = 0;      /* digits written so far */
    idx_t cnt = 0;      /* 4s seen so far */
    seq_t odd = 1;

    while (1) {
        int d[128];
        int len = 0;
        int c4 = 0;
        seq_t t = odd;
        do {
            int dg = (int)(long long)(t % 6);
            d[len++] = dg;       /* least significant first */
            if (dg == 4) c4++;
            t /= 6;
        } while (t > 0);

        if (cnt + (idx_t)c4 >= n) {
            idx_t need = n - cnt;   /* which 4 within this number (1-based) */
            for (int i = len - 1; i >= 0; --i) {
                if (d[i] == 4) {
                    --need;
                    if (need == 0) {
                        idx_t pos = cum + (idx_t)(len - i);
                        return (seq_t)pos;
                    }
                }
            }
        }
        cnt += (idx_t)c4;
        cum += (idx_t)len;
        odd += 2;
    }
}
