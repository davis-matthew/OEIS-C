/*
 * A198186  Locations of records in A195199.
 * https://oeis.org/A198186
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th left-to-right record in A195199,
 *            where A195199(m) = least multiple k*m with tau(k*m) > 2*tau(m);
 *            computed by direct search
 * Range:     u8 n <= 21, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A198186_tau(uint64_t x)
{
    uint64_t t = 1;
    for (uint64_t p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            uint64_t e = 0;
            while (x % p == 0) { x /= p; ++e; }
            t *= e + 1;
        }
    }
    if (x > 1) t *= 2;
    return t;
}

static uint64_t A198186_f(uint64_t m)
{
    uint64_t t2 = 2 * A198186_tau(m);
    for (uint64_t k = 1;; ++k) {
        if (A198186_tau(k * m) > t2) return k * m;
    }
}

#define A198186_MAX 4096
static uint64_t A198186_rec[A198186_MAX];
static size_t A198186_cnt = 0;
static uint64_t A198186_next = 1;
static uint64_t A198186_best = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A198186_cnt < (size_t)n && A198186_cnt < A198186_MAX) {
        uint64_t v = A198186_f(A198186_next);
        if (v > A198186_best) {
            A198186_best = v;
            A198186_rec[A198186_cnt++] = A198186_next;
        }
        ++A198186_next;
    }
    return (seq_t)A198186_rec[(size_t)n - 1];
}
