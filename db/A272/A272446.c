/*
 * A272446  Numbers n such that A054640(n) is not divisible by n.
 * https://oeis.org/A272446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer k with A054640(k) = Prod_{i=1..k}
 *            (prime(i)+1) not divisible by k; found by search, testing
 *            prime-power valuations of k in the product
 * Range:     u8 n <= 34, u16 n <= 3055, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *g_isc = NULL;
static uint64_t *g_pr = NULL;
static size_t g_pc = 0;
static uint64_t g_lim = 0;

static void grow_sieve(size_t need)
{
    uint64_t L = g_lim ? g_lim : 1024;
    for (;;) {
        if (L != g_lim || g_pc < need) {
            free(g_isc);
            free(g_pr);
            g_isc = (unsigned char *)malloc((size_t)L + 1);
            for (uint64_t i = 0; i <= L; i++) g_isc[i] = 1;
            g_isc[0] = 0;
            if (L >= 1) g_isc[1] = 0;
            for (uint64_t i = 2; i * i <= L; i++)
                if (g_isc[i])
                    for (uint64_t j = i * i; j <= L; j += i) g_isc[j] = 0;
            size_t c = 0;
            for (uint64_t i = 2; i <= L; i++) if (g_isc[i]) c++;
            g_pr = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
            c = 0;
            for (uint64_t i = 2; i <= L; i++) if (g_isc[i]) g_pr[c++] = i;
            g_pc = c;
            g_lim = L;
        }
        if (g_pc >= need) return;
        L *= 2;
    }
}

static bool not_divisible(uint64_t n)
{
    if (n <= 1) return false;
    grow_sieve((size_t)n);
    uint64_t pn = g_pr[n - 1];
    uint64_t m = n;
    for (uint64_t q = 2; q * q <= m || m > 1; q++) {
        if (q * q > m) q = m;
        if (m % q) continue;
        unsigned e = 0;
        while (m % q == 0) { m /= q; e++; }
        unsigned total = 0;
        for (uint64_t M = q; M <= pn + 1 && total < e; ) {
            for (uint64_t x = M - 1; x <= pn; x += M) {
                if (x >= 2 && g_isc[x]) {
                    total++;
                    if (total >= e) break;
                }
            }
            if (M > (pn + 1) / q) break;
            M *= q;
        }
        if (total < e) return true;
        if (m == 1) break;
    }
    return false;
}

static uint64_t *g_terms = NULL;
static size_t g_tcnt = 0, g_tcap = 0;
static uint64_t g_next = 1;

seq_t a(idx_t n)
{
    while (g_tcnt < (size_t)n) {
        if (not_divisible(g_next)) {
            if (g_tcnt == g_tcap) {
                g_tcap = g_tcap ? g_tcap * 2 : 1024;
                g_terms = (uint64_t *)realloc(g_terms, g_tcap * sizeof(uint64_t));
            }
            g_terms[g_tcnt++] = g_next;
        }
        g_next++;
    }
    return (seq_t)g_terms[n - 1];
}
