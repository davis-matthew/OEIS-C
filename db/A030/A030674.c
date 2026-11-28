/*
 * A030674  Cube root of A030673.
 * https://oeis.org/A030674
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A030673(n)^(1/3), the smallest r such that r^3 begins
 *            with the n-th prime; found by search over the number of trailing
 *            digits k
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 48, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A030674_nth_prime(uint64_t n)
{
    uint64_t cnt = 0, c = 1;
    while (cnt < n) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

/* smallest r with r^3 >= x */
static seq_t A030674_ceil_cbrt(seq_t x)
{
    seq_t hi = 1;
    while (hi * hi * hi < x) hi <<= 1;
    seq_t lo = 0;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid * mid * mid >= x) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t p = A030674_nth_prime((uint64_t)n);
    seq_t pw = 1;
    for (;;) {
        seq_t lo = (seq_t)p * pw;
        seq_t hi = ((seq_t)p + 1) * pw;
        seq_t r = A030674_ceil_cbrt(lo);
        if (r * r * r < hi) return r;
        pw *= 10;
    }
}
