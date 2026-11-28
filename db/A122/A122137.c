/*
 * A122137  Indices n such that A122136[n] = 1, or A024450[n] divides
 *          A002110[n].
 * https://oeis.org/A122137
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index m such that A024450(m) divides A002110(m),
 *            i.e. S(m) = Sum_{k=1..m} prime(k)^2 is squarefree with all prime
 *            factors <= prime(m); found by search
 * Range:     u8 none, u16 none, u32 n <= 20, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *g_pr = NULL;
static size_t g_pr_cnt = 0, g_pr_cap = 0;
static uint64_t *g_found = NULL;
static size_t g_found_cnt = 0, g_found_cap = 0;
static uint64_t g_cur = 0;
static seq_t g_sum = 0;
static bool g_init = false;

static void add_next_prime(void)
{
    if (g_pr_cnt == g_pr_cap) {
        size_t nc = g_pr_cap ? g_pr_cap * 2 : 256;
        uint32_t *np = (uint32_t *)realloc(g_pr, nc * sizeof(uint32_t));
        if (!np) exit(1);
        g_pr = np;
        g_pr_cap = nc;
    }
    if (g_pr_cnt == 0) {
        g_pr[g_pr_cnt++] = 2;
        return;
    }
    uint32_t c = g_pr[g_pr_cnt - 1] + (g_pr_cnt == 1 ? 1 : 2);
    for (;; c += 2) {
        bool ok = true;
        for (size_t i = 0; i < g_pr_cnt; ++i) {
            uint64_t p = g_pr[i];
            if (p * p > c) break;
            if (c % p == 0) { ok = false; break; }
        }
        if (ok) { g_pr[g_pr_cnt++] = c; return; }
    }
}

seq_t a(idx_t n)
{
    if (!g_init) {
        g_init = true;
        g_sum = 0;
    }
    while (g_found_cnt < (size_t)n) {
        g_cur++;
        add_next_prime();
        seq_t p = (seq_t)g_pr[g_cur - 1];
        g_sum += p * p;

        seq_t t = g_sum;
        bool good = true;
        for (size_t i = 0; i < (size_t)g_cur; ++i) {
            if (t == 1) break;
            seq_t q = (seq_t)g_pr[i];
            if (t % q == 0) {
                t /= q;
                if (t % q == 0) { good = false; break; }
            }
        }
        if (good && t == 1) {
            if (g_found_cnt == g_found_cap) {
                size_t nc = g_found_cap ? g_found_cap * 2 : 64;
                uint64_t *nf = (uint64_t *)realloc(g_found, nc * sizeof(uint64_t));
                if (!nf) exit(1);
                g_found = nf;
                g_found_cap = nc;
            }
            g_found[g_found_cnt++] = g_cur;
        }
    }
    return (seq_t)g_found[n - 1];
}
