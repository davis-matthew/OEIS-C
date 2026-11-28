/*
 * A131206  a(n) = (A002866(n+1) - A036691(n))/192.
 * https://oeis.org/A131206
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A002866(n+1) - A036691(n))/192, where A002866(n+1) =
 *            2^n*(n+1)! and A036691(n) = product of the first n composites.
 *            The factor 192 is cancelled out of each product's factors before
 *            multiplying
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 11, u64 n <= 17, u128 n <= 21,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 21 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

static idx_t A131206_gcd_small(idx_t x, idx_t y) {
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

/* Multiply factor f into *prod after cancelling what remains of the divisor *d */
static void A131206_mulcancel(seq_t *prod, idx_t f, idx_t *d) {
    if (*d > 1) {
        idx_t g = A131206_gcd_small(f, *d);
        f /= g;
        *d /= g;
    }
    *prod *= (seq_t)f;
}

/* A002866(n+1) / 192 = 2^n * (n+1)! / 192, valid for n >= 4 */
static seq_t A131206_x_div(idx_t n) {
    seq_t prod = (seq_t)1;
    idx_t d = 192;
    idx_t i;
    for (i = 2; i <= n + 1; i++) A131206_mulcancel(&prod, i, &d);
    for (i = 0; i < n; i++) A131206_mulcancel(&prod, 2, &d);
    return prod;
}

/* A036691(n) / 192, valid for n >= 4 */
static seq_t A131206_y_div(idx_t n) {
    seq_t prod = (seq_t)1;
    idx_t d = 192;
    idx_t count = 0;
    idx_t i = 4;
    while (count < n) {
        if (!is_prime(i)) {
            A131206_mulcancel(&prod, i, &d);
            count++;
        }
        i++;
    }
    return prod;
}

seq_t a(idx_t n) {
    if (n < 4) return (seq_t)0;
    seq_t x = A131206_x_div(n);
    seq_t y = A131206_y_div(n);
    return x - y;
}
