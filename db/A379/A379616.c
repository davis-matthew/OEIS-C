/*
 * A379616  Denominators of the partial sums of the reciprocals of the sum of
 *          bi-unitary divisors function (A188999).
 * https://oeis.org/A379616
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac
 * Formula:   a(n) = denominator(Sum_{k=1..n} 1/A188999(k)), A188999 = bi-unitary sigma
 *            (multiplicative; sigma(p^e) without the term p^(e/2) for even e); exact rational sum
 * Range:     u8 n <= 9, u16 n <= 24, u32 n <= 63, u64 n <= 160, u128 n <= 312,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bigrat.h"

static uint64_t A379616_bs(uint64_t n)
{
    uint64_t r = 1;
    for (uint64_t p = 2; n > 1; p++) {
        if (p * p > n) p = n;
        if (n % p) continue;
        unsigned e = 0;
        while (n % p == 0) { n /= p; e++; }
        uint64_t s = 1, t = 1;
        for (unsigned k = 1; k <= e; k++) { t *= p; if (!(e % 2 == 0 && k == e / 2)) s += t; }
        r *= s;
    }
    return r;
}

static br A379616_s;
static uint64_t A379616_K = 0;

seq_t a(idx_t n)
{
    br t = {0}, u = {0};
    if (A379616_K == 0 || (uint64_t)n < A379616_K) { br_set_i64(&A379616_s, 0, 1); A379616_K = 0; }
    while (A379616_K < (uint64_t)n) {
        A379616_K++;
        br_set_i64(&t, 1, A379616_bs(A379616_K));
        br_add(&u, &A379616_s, &t);
        br_copy(&A379616_s, &u);
    }
    br_free(&t); br_free(&u);
    return br_den_seq(&A379616_s);
}
