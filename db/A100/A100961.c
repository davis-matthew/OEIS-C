/*
 * A100961  For a decimal string s, let f(s) = decimal string ijk, where i =
 *          number of even digits in s, j = number of odd digits in s, k=i+j
 *          (see A171797). Start with s = decimal expansion of n; a(n) =
 *          number of applications of f needed to reach the string 123.
 * https://oeis.org/A100961
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = least t >= 0 with f^t(n) = "123"
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdio.h>
#include <string.h>

/* f(s) = decimal(#even digits) . decimal(#odd digits) . decimal(length) */
seq_t a(idx_t n)
{
    char s[64], t[64];
    unsigned long long steps = 0;
    snprintf(s, sizeof s, "%llu", (unsigned long long)n);
    while (strcmp(s, "123") != 0) {
        unsigned ev = 0, od = 0;
        for (const char *c = s; *c; c++) { if ((*c - '0') % 2 == 0) ev++; else od++; }
        snprintf(t, sizeof t, "%u%u%u", ev, od, ev + od);
        strcpy(s, t);
        steps++;
    }
    return (seq_t)steps;
}
