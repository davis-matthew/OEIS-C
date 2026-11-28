/*
 * A039972  An example of a d-perfect sequence: a(n) = A007317(n) mod 3.
 * https://oeis.org/A039972
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007317(n) mod 3, where A007317(1) = 1, A007317(n) = 1 +
 *            Sum_{i=1..n-1} A007317(i)*A007317(n-i), computed mod 3
 * Range:     u8 n <= 6561, u16 n <= 6561, u32 n <= 6561, u64 n <= 6561,
 *            u128 n <= 6561, big any n
 * Validated: full, pass, 6561 terms through n = 6561 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static unsigned char *c3_tab = (unsigned char *)0;
static unsigned long long c3_len = 0; /* valid indices 1..c3_len */
static unsigned long long c3_cap = 0;

seq_t a(idx_t n) {
    unsigned long long N = (unsigned long long)n;
    unsigned long long m, i;
    if (N > c3_len) {
        if (N + 1 > c3_cap) {
            unsigned long long nc = N + 1;
            if (nc < 2 * c3_cap) nc = 2 * c3_cap;
            c3_tab = (unsigned char *)realloc(c3_tab, (size_t)nc);
            if (c3_tab == (unsigned char *)0) abort();
            c3_cap = nc;
        }
        for (m = c3_len + 1; m <= N; m++) {
            unsigned long long s = 0;
            if (m == 1) {
                c3_tab[1] = 1;
                continue;
            }
            for (i = 1; 2 * i < m; i++) s += (unsigned)(c3_tab[i] * c3_tab[m - i]);
            s = (2 * s) % 3;
            if (m % 2 == 0) s += (unsigned)(c3_tab[m / 2] * c3_tab[m / 2]);
            c3_tab[m] = (unsigned char)((s + 1) % 3);
        }
        c3_len = N;
    }
    return (seq_t)c3_tab[N];
}
