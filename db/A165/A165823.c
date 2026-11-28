/*
 * A165823  Interleaved terms of A002445 and 2*A141421.
 * https://oeis.org/A165823
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(2k) = A002445(k) = prod_{p prime, (p-1) | 2k} p; a(2k+1) =
 *            2*A141421(k), A141421(k) = prod_{i=1..k} 12 * prod_{p>3 prime,
 *            (p-1)/2 | i} p; computed directly from these products
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 18, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a165823_is_prime(uint64_t p) {
    if (p < 2) return false;
    if (p < 4) return true;
    if (p % 2 == 0 || p % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= p; i += 6) {
        if (p % i == 0 || p % (i + 2) == 0) return false;
    }
    return true;
}

/* Denominator of B_m for even m (m = 2k): product of primes p with (p-1) | m; m>0 */
static seq_t a165823_bern_den(uint64_t m) {
    seq_t res = 1;
    if (m == 0) return res;
    for (uint64_t d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            if (a165823_is_prime(d + 1)) res = res * (seq_t)(d + 1);
            uint64_t d2 = m / d;
            if (d2 != d && a165823_is_prime(d2 + 1)) res = res * (seq_t)(d2 + 1);
        }
    }
    return res;
}

static seq_t a165823_a141421(uint64_t k) {
    seq_t res = 1;
    for (uint64_t i = 1; i <= k; i++) {
        res = res * (seq_t)12;
        for (uint64_t d = 1; d * d <= i; d++) {
            if (i % d == 0) {
                if (d >= 2 && a165823_is_prime(2 * d + 1)) res = res * (seq_t)(2 * d + 1);
                uint64_t d2 = i / d;
                if (d2 != d && d2 >= 2 && a165823_is_prime(2 * d2 + 1)) res = res * (seq_t)(2 * d2 + 1);
            }
        }
    }
    return res;
}

seq_t a(idx_t n) {
    if (n % 2 == 0) {
        return a165823_bern_den((uint64_t)n);
    }
    return (seq_t)2 * a165823_a141421((uint64_t)((n - 1) / 2));
}
