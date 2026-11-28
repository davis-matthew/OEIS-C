/*
 * A362041  a(0) = 1; for n > 0, a(n) is the largest k < A013929(n) such that
 *          rad(k) = rad(A013929(n)), where rad(n) = A007947(n).
 * https://oeis.org/A362041
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1; for n>0, a(n) = largest k < m with rad(k) = rad(m),
 *            where m = A013929(n) (n-th non-squarefree number); found by
 *            search
 * Range:     u8 n <= 98, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 8679
 * Validated: full, timeout, 8680 terms through n = 8679 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A362041_rad(seq_t x)
{
    seq_t result = 1;
    seq_t m = x;
    if (m % 2 == 0) {
        result *= 2;
        while (m % 2 == 0) m /= 2;
    }
    for (seq_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            result *= p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) result *= m;
    return result;
}

static seq_t A362041_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;

    /* find m = n-th non-squarefree number */
    seq_t m = 3;
    idx_t cnt = 0;
    while (cnt < n) {
        m++;
        if (A362041_rad(m) != m) cnt++;
    }

    seq_t r = A362041_rad(m);
    seq_t j = m / r - 1;
    while (j > 1) {
        seq_t t = j;
        for (;;) {
            seq_t g = A362041_gcd(t, r);
            if (g == 1) break;
            t /= g;
        }
        if (t == 1) break;
        j--;
    }
    return r * j;
}
