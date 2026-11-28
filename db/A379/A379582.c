/*
 * A379582  Denominators of the partial alternating sums of the reciprocals of
 *          the powerfree part function (A055231).
 * https://oeis.org/A379582
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac
 * Formula:   a(n) = denominator of Sum_{k=1..n} (-1)^(k+1)/A055231(k), A055231(k) = product of the
 *            primes dividing k exactly once; exact rational sum
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 30, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/bigrat.h"

static uint64_t A379582_pf(uint64_t n)
{
    uint64_t r = 1;
    for (uint64_t p = 2; n > 1; p++) {
        if (p * p > n) p = n;
        if (n % p) continue;
        unsigned e = 0;
        while (n % p == 0) { n /= p; e++; }
        if (e == 1) r *= p;
    }
    return r;
}

static br A379582_s;
static uint64_t A379582_K = 0;

seq_t a(idx_t n)
{
    br t = {0}, u = {0};
    if (A379582_K == 0 || (uint64_t)n < A379582_K) { br_set_i64(&A379582_s, 0, 1); A379582_K = 0; }
    while (A379582_K < (uint64_t)n) {
        A379582_K++;
        br_set_i64(&t, (A379582_K & 1) ? 1 : -1, A379582_pf(A379582_K));
        br_add(&u, &A379582_s, &t);
        br_copy(&A379582_s, &u);
    }
    br_free(&t); br_free(&u);
    return br_den_seq(&A379582_s);
}
