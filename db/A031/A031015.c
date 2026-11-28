/*
 * A031015  a(n)=least k such that base 7 representation of n begins at s(k),
 *          where s=A031007.
 * https://oeis.org/A031015
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-7 digits of n (most
 *            significant first) equal s(k..k+L-1), where s = A031007 (offset
 *            0) and L is the number of base-7 digits of n. The code finds k
 *            by a linear scan of the stream s
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    int d[64];
    int L = 0;
    {
        int tmp[64];
        int t = 0;
        idx_t x = n;
        while (x > 0) {
            tmp[t++] = (int)(x % 7);
            x /= 7;
        }
        for (int i = 0; i < t; ++i) d[i] = tmp[t - 1 - i];
        L = t;
    }
    if (L == 0) return (seq_t)0;

    int w[64];
    uint64_t count = 0;
    for (uint64_t r = 0;; ++r) {
        /* digits of r in base 7, least significant first (0 gives a single 0) */
        int rd[64];
        int m = 0;
        uint64_t y = r;
        if (y == 0) {
            rd[m++] = 0;
        } else {
            while (y > 0) {
                rd[m++] = (int)(y % 7);
                y /= 7;
            }
        }
        for (int i = 0; i < m; ++i) {
            if (count < (uint64_t)L) {
                w[count] = rd[i];
            } else {
                for (int j = 0; j + 1 < L; ++j) w[j] = w[j + 1];
                w[L - 1] = rd[i];
            }
            ++count;
            if (count >= (uint64_t)L) {
                int ok = 1;
                for (int j = 0; j < L; ++j) {
                    if (w[j] != d[j]) { ok = 0; break; }
                }
                if (ok) return (seq_t)(count - (uint64_t)L);
            }
        }
    }
}
