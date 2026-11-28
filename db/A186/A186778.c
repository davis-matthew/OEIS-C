/*
 * A186778  Solutions n of the equation A064380(n)-A000010(n)=2 in integers
 *          n>=2.
 * https://oeis.org/A186778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer m >= 2 with A064380(m) - A000010(m) = 2,
 *            found by searching m upward. A064380(m) is the number of k <=
 *            m-1 such that (v_p(k) AND v_p(m)) = 0 bitwise for every prime p
 *            | m; it is counted by recursing over the allowed exact
 *            valuations of each prime
 * Range:     u8 n <= 11, u16 n <= 420, u32 n <= 420, u64 n <= 420,
 *            u128 n <= 420, big any n
 * Validated: full, pass, 420 terms through n = 420 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t *g_terms = NULL;
static size_t g_cnt = 0, g_cap = 0;
static uint64_t g_next = 2;

static uint64_t g_pr[20];
static uint64_t g_ex[20];
static size_t g_pc;

/* number of k <= N whose valuations for primes i..pc-1 satisfy the condition */
static uint64_t cnt_rec(uint64_t N, size_t i)
{
    if (N == 0) return 0;
    if (i == g_pc) return N;
    uint64_t p = g_pr[i], e = g_ex[i], total = 0;
    uint64_t pf = 1, f = 0;
    while (pf <= N) {
        if ((f & e) == 0) {
            uint64_t a1 = cnt_rec(N / pf, i + 1);
            uint64_t a2 = cnt_rec(N / pf / p, i + 1);
            total += a1 - a2;
        }
        if (pf > N / p) break;
        pf *= p;
        f++;
    }
    return total;
}

static bool test_m(uint64_t m)
{
    uint64_t t = m, phi = 1;
    g_pc = 0;
    for (uint64_t d = 2; d * d <= t; d++) {
        if (t % d == 0) {
            uint64_t e = 0;
            phi *= d - 1;
            t /= d; e++;
            while (t % d == 0) { t /= d; e++; phi *= d; }
            g_pr[g_pc] = d; g_ex[g_pc] = e; g_pc++;
        }
    }
    if (t > 1) {
        phi *= t - 1;
        g_pr[g_pc] = t; g_ex[g_pc] = 1; g_pc++;
    }
    uint64_t iphi = cnt_rec(m - 1, 0);
    return iphi == phi + 2;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while ((uint64_t)g_cnt < (uint64_t)n) {
        uint64_t m = g_next++;
        if (test_m(m)) {
            if (g_cnt == g_cap) {
                g_cap = g_cap ? g_cap * 2 : 256;
                g_terms = (uint64_t *)realloc(g_terms, g_cap * sizeof(uint64_t));
            }
            g_terms[g_cnt++] = m;
        }
    }
    return (seq_t)g_terms[n - 1];
}
