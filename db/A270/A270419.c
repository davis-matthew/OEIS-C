/*
 * A270419  Denominator of the rational number obtained when the exponents in
 *          prime factorization of n are reinterpreted as alternating binary
 *          sums (A065620).
 * https://oeis.org/A270419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, frac, mult
 * Formula:   multiplicative, a(p^e) = p^(-A065620(e)) if e is evil (even
 *            popcount), else 1; A065620(e) = alternating sum of 2^k over set
 *            bits of e from lowest, starting with +
 * Range:     u8 n <= 12167, u16 n <= 12167, u32 n <= 12167, u64 n <= 12167,
 *            u128 n <= 12167, big any n
 * Validated: full, pass, 12167 terms through n = 12167 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t A270419_alt(uint64_t e)
{
    int64_t r = 0;
    int sign = 1;
    while (e != 0) {
        uint64_t mask = e & (~e + 1);
        int64_t term = (int64_t)mask;
        if (sign > 0) r += term; else r -= term;
        e -= mask;
        sign = -sign;
    }
    return r;
}

static void A270419_apply(seq_t *res, uint64_t p, uint64_t e)
{
    if (__builtin_popcountll(e) % 2 != 0) return;
    int64_t k = -A270419_alt(e);
    for (int64_t i = 0; i < k; i++) *res = *res * (seq_t)p;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    uint64_t x = (uint64_t)n;
    if (x <= 1) return res;
    for (uint64_t d = 2; d <= x / d; d += (d == 2 ? 1 : 2)) {
        if (x % d == 0) {
            uint64_t e = 0;
            while (x % d == 0) { x /= d; e++; }
            A270419_apply(&res, d, e);
        }
    }
    if (x > 1) A270419_apply(&res, x, 1);
    return res;
}
