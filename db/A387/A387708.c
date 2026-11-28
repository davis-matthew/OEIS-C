/*
 * A387708  a(n) = A337541(A023196(n)), where A337541 is the number of
 *          divisors d of n for which sigma(A003961(d)) >= 2*sigma(d), and
 *          A023196 lists the nondeficient numbers, numbers k such that
 *          sigma(k) >= 2*k.
 * https://oeis.org/A387708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{d : d | m, sigma(A003961(d)) >= 2*sigma(d)} where m =
 *            A023196(n) is the n-th k with sigma(k) >= 2k; computed by a
 *            sieve for nondeficient numbers plus divisor enumeration
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t *A387708_nd = 0;
static uint64_t A387708_cnt = 0;

static void A387708_build(uint64_t L) {
    uint64_t *sg = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    if (!sg) return;
    for (uint64_t i = 1; i <= L; i++)
        for (uint64_t j = i; j <= L; j += i)
            sg[j] += i;
    free(A387708_nd);
    A387708_nd = (uint64_t *)malloc(((size_t)L / 2 + 2) * sizeof(uint64_t));
    A387708_cnt = 0;
    if (A387708_nd) {
        for (uint64_t k = 1; k <= L; k++)
            if (sg[k] >= 2 * k) A387708_nd[A387708_cnt++] = k;
    }
    free(sg);
}

static bool A387708_test(uint64_t d) {
    uint64_t s = 1, t = 1, m = d;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            uint64_t ps = 1, pp = 1, qs = 1, qp = 1;
            while (m % p == 0) {
                m /= p;
                pp *= p; ps += pp;
                qp *= q; qs += qp;
            }
            s *= ps;
            t *= qs;
        }
    }
    if (m > 1) {
        s *= (m + 1);
        t *= (next_prime(m) + 1);
    }
    return t >= 2 * s;
}

static uint64_t A387708_limit = 0;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A387708_cnt < (uint64_t)n) {
        A387708_limit = A387708_limit ? A387708_limit * 2 : 65536;
        A387708_build(A387708_limit);
        if (!A387708_nd) return 0;
    }
    uint64_t m = A387708_nd[n - 1];
    uint64_t c = 0;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            if (A387708_test(d)) c++;
            uint64_t e = m / d;
            if (e != d && A387708_test(e)) c++;
        }
    }
    return (seq_t)c;
}
