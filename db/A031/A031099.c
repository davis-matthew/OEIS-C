/*
 * A031099  a(n)=least k such that base 9 representation of n begins at s(k),
 *          where s=A031098.
 * https://oeis.org/A031099
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-9 digits of n appear in the
 *            digit stream s = A031098 starting at position k; computed by
 *            streaming s (complemented base-9 digits of 1,2,3,...) through a
 *            KMP matcher
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A031099_search(idx_t n)
{
    unsigned char pat[40];
    int fail[40];
    int L = 0, i, j;
    unsigned char tmp[40];
    idx_t t = n;
    while (t > 0) { tmp[L++] = (unsigned char)(t % 9); t /= 9; }
    for (i = 0; i < L; i++) pat[i] = tmp[L - 1 - i];

    fail[0] = 0;
    j = 0;
    for (i = 1; i < L; i++) {
        while (j > 0 && pat[i] != pat[j]) j = fail[j - 1];
        if (pat[i] == pat[j]) j++;
        fail[i] = j;
    }

    idx_t pos = 0;
    idx_t m = 1;
    j = 0;
    for (;;) {
        unsigned char d[40];
        int len = 0;
        idx_t u = m;
        while (u > 0) { d[len++] = (unsigned char)(u % 9); u /= 9; }
        for (i = len - 1; i >= 0; i--) {
            unsigned char c = (unsigned char)(8 - d[i]);
            pos++;
            while (j > 0 && pat[j] != c) j = fail[j - 1];
            if (pat[j] == c) j++;
            if (j == L) return (seq_t)(pos - (idx_t)L + 1);
        }
        m++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return A031099_search(n);
}
