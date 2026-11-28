/*
 * A356311  Numbers k for which A003415(k) and A276086(k) are relatively
 *          prime, where A003415 is the arithmetic derivative, and A276086 is
 *          the primorial base exp-function.
 * https://oeis.org/A356311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 0 (k=0 is a(1)) with gcd(A003415(k),
 *            A276086(k)) = 1; found by search. A276086(k) = prod
 *            prime(i+1)^d_i with d_i the primorial-base digits of k, so the
 *            gcd is 1 iff no prime with nonzero digit divides k'
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A356311_deriv(uint64_t n) {
    if (n < 2) return 0;
    uint64_t res = 0, rem = n;
    for (uint64_t p = 2; p * p <= rem; p++) {
        unsigned e = 0;
        while (rem % p == 0) { rem /= p; e++; }
        if (e) res += (n / p) * e;
    }
    if (rem > 1) res += n / rem;
    return res;
}

static bool A356311_good(uint64_t k) {
    static const uint32_t pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    uint64_t d = A356311_deriv(k);
    uint64_t r = k;
    for (int i = 0; i < 20 && r > 0; i++) {
        uint64_t dig = r % pr[i];
        r /= pr[i];
        if (dig && d % pr[i] == 0) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t k = 0;
    for (;; k++) {
        if (A356311_good(k)) {
            count++;
            if (count == (uint64_t)n) return (seq_t)k;
        }
    }
}
