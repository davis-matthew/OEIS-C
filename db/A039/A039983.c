/*
 * A039983  An example of a d-perfect sequence.
 * https://oeis.org/A039983
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A108629(n) mod 2, where A = A108629 g.f. satisfies
 *            (1+x+x^2)*A^2 - (1+x)*A + x = 0; mod 2, A^2 = A(x^2), so a(n) =
 *            [n==1] + b(n) + b(n-1) + b(n-2) + a(n-1) mod 2, with b(2k)=a(k),
 *            b(odd)=0, a(0)=0
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static unsigned char *g_par = NULL;
static idx_t g_cap = 0;
static idx_t g_done = 0;

static unsigned char sq_par(const unsigned char *p, idx_t m)
{
    /* coefficient of x^m in A(x^2) */
    if (m & 1) return 0;
    return p[m >> 1];
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > g_done) {
        if (n + 1 > g_cap) {
            idx_t nc = g_cap ? g_cap : 1024;
            while (nc < n + 1) nc <<= 1;
            unsigned char *np = (unsigned char *)realloc(g_par, (size_t)nc);
            if (!np) exit(EXIT_FAILURE);
            g_par = np;
            g_cap = nc;
        }
        if (g_done == 0) {
            g_par[0] = 0;
        }
        for (idx_t i = g_done + 1; i <= n; i++) {
            unsigned v = (i == 1) ? 1u : 0u;
            v ^= sq_par(g_par, i);
            v ^= sq_par(g_par, i - 1);
            if (i >= 2) v ^= sq_par(g_par, i - 2);
            v ^= g_par[i - 1];
            g_par[i] = (unsigned char)(v & 1u);
        }
        g_done = n;
    }
    return (seq_t)g_par[n];
}
