/*
 * A010333  Length of period of continued for sqrt(A003814(n)).
 * https://oeis.org/A010333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the period of the continued fraction of
 *            sqrt(k), where k = A003814(n) is the n-th non-square k whose
 *            period is odd (found by search)
 * Range:     u8 n <= 1734, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t A010333_isqrt(uint64_t x) {
    uint64_t r = 0, bit = (uint64_t)1 << 62;
    while (bit > x) bit >>= 2;
    while (bit != 0) {
        if (x >= r + bit) {
            x -= r + bit;
            r = (r >> 1) + bit;
        } else {
            r >>= 1;
        }
        bit >>= 2;
    }
    return r;
}

static uint64_t A010333_period(uint64_t k) {
    uint64_t a0 = A010333_isqrt(k);
    if (a0 * a0 == k) return 0;
    uint64_t m = 0, d = 1, t = a0, period = 0;
    do {
        m = d * t - m;
        d = (k - m * m) / d;
        t = (a0 + m) / d;
        period++;
    } while (t != 2 * a0);
    return period;
}

static uint64_t *A010333_periods = NULL;
static uint64_t A010333_n = 0, A010333_cap = 0, A010333_lastk = 0;

seq_t a(idx_t n) {
    while (A010333_n < n) {
        A010333_lastk++;
        uint64_t p = A010333_period(A010333_lastk);
        if (p % 2 == 1) {
            if (A010333_n == A010333_cap) {
                A010333_cap = A010333_cap ? A010333_cap * 2 : 1024;
                A010333_periods = (uint64_t *)realloc(A010333_periods, A010333_cap * sizeof(uint64_t));
            }
            A010333_periods[A010333_n++] = p;
        }
    }
    return (seq_t)A010333_periods[n - 1];
}
