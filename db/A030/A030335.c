/*
 * A030335  a(n)=least k such that base 3 representation of n begins as s(k),
 *          where s=A003137.
 * https://oeis.org/A030335
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-3 digits of n appear in the
 *            base-3 Champernowne string s (A003137) starting at position k.
 *            The code finds this by searching the string of 1..n written in
 *            base 3
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static int A030335_digits(idx_t m, char *out)
{
    char tmp[64];
    int len = 0;
    while (m > 0) {
        tmp[len++] = (char)(m % 3);
        m /= 3;
    }
    for (int i = 0; i < len; i++) out[i] = tmp[len - 1 - i];
    return len;
}

seq_t a(idx_t n)
{
    char pat[64];
    int plen = A030335_digits(n, pat);
    size_t cap = (size_t)n * (size_t)plen + 8;
    char *buf = (char *)malloc(cap);
    size_t L = 0;
    for (idx_t m = 1; m <= n; m++) {
        L += (size_t)A030335_digits(m, buf + L);
    }
    size_t res = 0;
    for (size_t pos = 0; pos + (size_t)plen <= L; pos++) {
        if (buf[pos] == pat[0] && memcmp(buf + pos, pat, (size_t)plen) == 0) {
            res = pos + 1;
            break;
        }
    }
    free(buf);
    return (seq_t)res;
}
