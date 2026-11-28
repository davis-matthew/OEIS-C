/*
 * A205595  A205592(A205594(n)).
 * https://oeis.org/A205595
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A205592(A205594(n)); A205592(2)=1,
 *            A205592(3k)=A205592(3k+1)=A205592(2k),
 *            A205592(3k+2)=2*A205592(2k+1); A205594 = m>=2 with A205592(m)>m,
 *            found by sieve scan (A205592 values are powers of 2, so only
 *            exponents are stored)
 * Range:     u8 none, u16 n <= 9, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *g_e = NULL;   /* exponent of 2 in A205592(m) */
static idx_t g_len = 0;
static idx_t *g_terms = NULL;
static size_t g_nterms = 0, g_cap = 0;
static idx_t g_scanned = 1;

static void A205592_extend(idx_t newlen)
{
    unsigned char *t = (unsigned char *)realloc(g_e, (size_t)newlen);
    if (!t) exit(1);
    g_e = t;
    for (idx_t i = g_len; i < newlen; ++i) {
        if (i < 3) { g_e[i] = 0; continue; }
        idx_t r = i % 3;
        if (r == 0)      g_e[i] = g_e[2 * (i / 3)];
        else if (r == 1) g_e[i] = g_e[2 * ((i - 1) / 3)];
        else             g_e[i] = (unsigned char)(g_e[2 * ((i - 2) / 3) + 1] + 1);
    }
    g_len = newlen;
}

seq_t a(idx_t n)
{
    while (g_nterms < n) {
        idx_t newlen = g_len ? g_len * 2 : 4096;
        A205592_extend(newlen);
        for (idx_t m = g_scanned + 1; m < g_len; ++m) {
            unsigned e = g_e[m];
            int gt = (e >= 63) ? 1 : (((uint64_t)1 << e) > (uint64_t)m);
            if (gt) {
                if (g_nterms == g_cap) {
                    g_cap = g_cap ? g_cap * 2 : 256;
                    idx_t *t = (idx_t *)realloc(g_terms, g_cap * sizeof(idx_t));
                    if (!t) exit(1);
                    g_terms = t;
                }
                g_terms[g_nterms++] = m;
            }
            g_scanned = m;
        }
    }
    idx_t m = g_terms[n - 1];
    unsigned e = g_e[m];
    seq_t r = (seq_t)1;
    for (unsigned i = 0; i < e; ++i) r = r * 2;
    return r;
}
