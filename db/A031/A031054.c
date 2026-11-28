/*
 * A031054  a(n)=least k such that base 8 representation of n begins at s(k),
 *          where s=A031045.
 * https://oeis.org/A031054
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that base-8 representation of n begins at
 *            s(k), where s = A031045 (concatenated reversed base-8 digits of
 *            0,1,2,...); computed by scanning the stream
 * Range:     u8 n <= 63, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    unsigned char p[32];
    int d = 0;
    {
        unsigned char tmp[32];
        idx_t t = n;
        int c = 0;
        while (t > 0) { tmp[c++] = (unsigned char)(t % 8); t /= 8; }
        for (int i = 0; i < c; i++) p[i] = tmp[c - 1 - i];
        d = c;
    }
    if (d == 0) return (seq_t)0;

    size_t cap = 1024, len = 0, next = 0;
    unsigned char *buf = (unsigned char *)malloc(cap);
    idx_t r = 0;
    for (;;) {
        /* append reversed base-8 digits of r */
        if (len + 32 > cap) {
            cap *= 2;
            buf = (unsigned char *)realloc(buf, cap);
        }
        if (r == 0) {
            buf[len++] = 0;
        } else {
            idx_t t = r;
            while (t > 0) { buf[len++] = (unsigned char)(t % 8); t /= 8; }
        }
        r++;
        while (next + (size_t)d <= len) {
            int ok = 1;
            for (int i = 0; i < d; i++) {
                if (buf[next + i] != p[i]) { ok = 0; break; }
            }
            if (ok) {
                free(buf);
                return (seq_t)next;
            }
            next++;
        }
    }
}
