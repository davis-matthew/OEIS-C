/*
 * A140073  Values of y in A033205.
 * https://oeis.org/A140073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = y where p = x^2 + 5*y^2 is the n-th term of A033205
 *            (primes 5 and p == 1, 9 mod 20), found by search
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A140073_ys = NULL;
static size_t A140073_cnt = 0, A140073_cap = 0;
static uint64_t A140073_next = 5;

static bool A140073_isprime(uint64_t n)
{
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return false;
    return true;
}

static uint64_t A140073_isqrt(uint64_t v)
{
    uint64_t r = 0;
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo <= hi) {
        uint64_t m = lo + (hi - lo) / 2;
        if (m * m <= v) { r = m; lo = m + 1; }
        else hi = m - 1;
    }
    return r;
}

static uint64_t A140073_find_y(uint64_t p)
{
    for (uint64_t y = 1; 5 * y * y <= p; y++) {
        uint64_t rem = p - 5 * y * y;
        uint64_t s = A140073_isqrt(rem);
        if (s * s == rem) return y;
    }
    return 0;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A140073_cnt < n) {
        uint64_t p = A140073_next;
        A140073_next += 2;
        if (p == 5 || p % 20 == 1 || p % 20 == 9) {
            if (A140073_isprime(p)) {
                if (A140073_cnt >= A140073_cap) {
                    size_t nc = A140073_cap ? A140073_cap * 2 : 64;
                    uint64_t *t = (uint64_t *)realloc(A140073_ys, nc * sizeof(uint64_t));
                    if (!t) abort();
                    A140073_ys = t;
                    A140073_cap = nc;
                }
                A140073_ys[A140073_cnt++] = A140073_find_y(p);
            }
        }
    }
    return (seq_t)A140073_ys[n - 1];
}
