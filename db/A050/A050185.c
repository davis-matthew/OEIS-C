/*
 * A050185  T(2n+7,n), array T as in A051168; a count of Lyndon words.
 * https://oeis.org/A050185
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n+7,n) with T(h,k) = (1/h)*Sum_{d|gcd(h,k)}
 *            mu(d)*C(h/d,k/d); gcd(2n+7,n)=gcd(7,n), so a(n) = (C(2n+7,n) -
 *            [7|n]*C((2n+7)/7,n/7))/(2n+7)
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 12, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A050185_binom(idx_t n, idx_t k)
{
    seq_t r = 1;
    idx_t i;
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    for (i = 0; i < k; i++) {
        r = r * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t h = 2 * n + 7;
    seq_t total = A050185_binom(h, n);
    if (n % 7 == 0) {
        total -= A050185_binom(h / 7, n / 7);
    }
    return total / (seq_t)h;
}
