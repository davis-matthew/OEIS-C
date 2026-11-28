/*
 * A138684  First differences of A138683.
 * https://oeis.org/A138684
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A138683(n+1) - A138683(n), where A138683 is built
 *            greedily: A138683(1)=2, and each later term is the smallest
 *            integer greater than the previous term such that its sum with
 *            every earlier term is not in A001333 (1, 3, 7, 17, 41, ...).
 *            Computed by search, with a bitmap of chosen terms
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

static unsigned long long *g138684_v = NULL;
static size_t g138684_len = 0, g138684_cap = 0;
static unsigned char *g138684_in = NULL;
static size_t g138684_incap = 0;
static unsigned long long g138684_pell[64];
static int g138684_np = 0;

static void g138684_init(void)
{
    g138684_pell[0] = 1;
    g138684_pell[1] = 3;
    g138684_np = 2;
    while (g138684_np < 62) {
        g138684_pell[g138684_np] = 2 * g138684_pell[g138684_np - 1] + g138684_pell[g138684_np - 2];
        g138684_np++;
    }
}

static void g138684_ensure(size_t need_len, size_t need_val)
{
    if (need_len > g138684_cap) {
        size_t nc = g138684_cap ? g138684_cap * 2 : 1024;
        while (nc < need_len) nc *= 2;
        g138684_v = (unsigned long long *)realloc(g138684_v, nc * sizeof(unsigned long long));
        g138684_cap = nc;
    }
    if (need_val + 1 > g138684_incap) {
        size_t nc = g138684_incap ? g138684_incap * 2 : 4096;
        while (nc < need_val + 1) nc *= 2;
        g138684_in = (unsigned char *)realloc(g138684_in, nc);
        memset(g138684_in + g138684_incap, 0, nc - g138684_incap);
        g138684_incap = nc;
    }
}

static void g138684_extend(size_t n)
{
    if (g138684_np == 0) g138684_init();
    if (g138684_len == 0) {
        g138684_ensure(16, 16);
        g138684_v[0] = 2;
        g138684_in[2] = 1;
        g138684_len = 1;
    }
    while (g138684_len < n) {
        unsigned long long prev = g138684_v[g138684_len - 1];
        unsigned long long c = prev + 1;
        for (;;) {
            bool bad = false;
            for (int i = 0; i < g138684_np; i++) {
                unsigned long long p = g138684_pell[i];
                if (p <= c) continue;
                if (p - c > prev) break;
                if (g138684_in[p - c]) { bad = true; break; }
            }
            if (!bad) break;
            c++;
        }
        g138684_ensure(g138684_len + 1, (size_t)c);
        g138684_v[g138684_len++] = c;
        g138684_in[c] = 1;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    g138684_extend((size_t)n + 1);
    return (seq_t)(g138684_v[n] - g138684_v[n - 1]);
}
