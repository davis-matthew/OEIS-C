/*
 * A166945  Records of first differences of A166944.
 * https://oeis.org/A166945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. A166944: a(1)=2; a(n) = a(n-1) + gcd(n, a(n-1)) if n
 *            even, a(n) = a(n-1) + gcd(n-2, a(n-1)) if n odd. This sequence
 *            lists the record values of the first differences of A166944.
 *            While the differences are 1, a(i) = i + d, so the next
 *            difference > 1 comes at the smallest i with gcd(i, d-1) >...
 * Range:     u8 n <= 6, u16 n <= 14, u32 n <= 30, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   factor_uint64, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"
#include "../utils/factor_uint64.h"

static uint64_t A166945_n = 1, A166945_a = 2, A166945_max = 0;
static uint64_t A166945_rec[130];
static idx_t A166945_cnt = 0;

static void A166945_direct(void)
{
    uint64_t i = A166945_n + 1;
    uint64_t m = (i & 1) ? i - 2 : i;
    uint64_t g = gcd_u64(m, A166945_a);
    A166945_a += g;
    A166945_n = i;
    if (g > A166945_max) {
        A166945_max = g;
        A166945_rec[A166945_cnt++] = g;
    }
}

static void A166945_advance(void)
{
    uint64_t n = A166945_n, a = A166945_a;
    if (n < 4 || a - n < 2) {
        A166945_direct();
        return;
    }
    uint64_t d = a - n;
    uint64_t best = 0;
    uint64_t fac[20];
    int ex[20];
    int cnt = 0;

    /* even i: gcd(i, d-1) > 1 */
    factor_uint64(d - 1, fac, ex, &cnt);
    for (int k = 0; k < cnt; k++) {
        uint64_t p = fac[k], i;
        if (p == 2) {
            i = ((n + 1) & 1) ? n + 2 : n + 1;
        } else {
            uint64_t s = 2 * p;
            i = ((n + 1 + s - 1) / s) * s;
        }
        if (best == 0 || i < best) best = i;
    }
    /* odd i: gcd(i-2, d+1) > 1 */
    cnt = 0;
    factor_uint64(d + 1, fac, ex, &cnt);
    for (int k = 0; k < cnt; k++) {
        uint64_t q = fac[k];
        if (q == 2) continue;
        uint64_t t = (n - 2) / q + 1;
        if ((t & 1) == 0) t++;
        uint64_t i = 2 + q * t;
        if (best == 0 || i < best) best = i;
    }
    if (best == 0 || best <= n + 1) {
        A166945_direct();
        return;
    }
    A166945_a = a + (best - 1 - n);
    A166945_n = best - 1;
    A166945_direct();
}

seq_t a(idx_t n)
{
    while (A166945_cnt < (idx_t)n && A166945_cnt < 128) {
        A166945_advance();
    }
    return (seq_t)A166945_rec[n - 1];
}
