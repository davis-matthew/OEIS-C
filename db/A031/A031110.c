/*
 * A031110  a(n)=least k such that base 9 representation of n begins at s(k),
 *          where s=A031100.
 * https://oeis.org/A031110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-9 digits of n occur in the
 *            digit string s = A031100 (concatenated base-9 digits of the odd
 *            numbers 1,3,5,...) starting at position k; computed by searching
 *            a generated prefix of s
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    unsigned char d[40];
    size_t len = 0;
    {
        unsigned char tmp[40];
        size_t t = 0;
        idx_t x = n;
        do { tmp[t++] = (unsigned char)(x % 9); x /= 9; } while (x != 0);
        while (t > 0) d[len++] = tmp[--t];
    }

    size_t cap = 4096;
    size_t searched = 0; /* start positions already checked */
    for (;;) {
        unsigned char *buf = (unsigned char *)malloc(cap + 64);
        size_t sz = 0;
        uint64_t m = 1;
        while (sz < cap) {
            unsigned char dg[40];
            size_t i = 0;
            uint64_t t = m;
            do { dg[i++] = (unsigned char)(t % 9); t /= 9; } while (t != 0);
            while (i > 0) buf[sz++] = dg[--i];
            m += 2;
        }
        if (sz >= len) {
            for (size_t p = searched; p + len <= sz; p++) {
                size_t j = 0;
                while (j < len && buf[p + j] == d[j]) j++;
                if (j == len) {
                    free(buf);
                    return (seq_t)(p + 1);
                }
            }
            searched = sz - len + 1;
        }
        free(buf);
        cap *= 2;
    }
}
