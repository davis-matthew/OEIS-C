/*
 * A356314  Positions of primorial numbers (A002110) in A356309.
 * https://oeis.org/A356314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that A356309(k) is a primorial
 *            (A002110); computed by search
 * Range:     u8 n <= 45, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t a356314_pr[400];
static int a356314_np = 0;

static void a356314_init(void)
{
    uint32_t c;
    if (a356314_np) return;
    for (c = 2; a356314_np < 400; c++) {
        bool ok = true;
        int i;
        for (i = 0; i < a356314_np; i++) {
            if ((uint64_t)a356314_pr[i] * a356314_pr[i] > c) break;
            if (c % a356314_pr[i] == 0) { ok = false; break; }
        }
        if (ok) a356314_pr[a356314_np++] = c;
    }
}

/* least j >= k with gcd(k, A276086(j)) == 1 */
static uint64_t a356314_a356309(uint64_t k)
{
    uint64_t j;
    for (j = k;; j++) {
        uint64_t val = j;
        bool bad = false;
        int i;
        for (i = 0; i < a356314_np && val > 0; i++) {
            uint64_t p = a356314_pr[i];
            uint64_t d = val % p;
            if (d != 0 && k % p == 0) { bad = true; break; }
            val /= p;
        }
        if (!bad) return j;
    }
}

static bool a356314_is_primorial(uint64_t v)
{
    uint64_t prod = 1;
    int i = 0;
    while (prod < v && i < a356314_np) prod *= a356314_pr[i++];
    return prod == v;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t cnt = 0;
    a356314_init();
    while (cnt < (uint64_t)n) {
        k++;
        if (a356314_is_primorial(a356314_a356309(k))) cnt++;
    }
    return (seq_t)k;
}
