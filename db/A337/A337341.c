/*
 * A337341  a(n) = A337339(n) - n.
 * https://oeis.org/A337341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A337339(n) - n, where A337339(n) = ((s+1)/2)/gcd((s+1)/2,
 *            1+sigma(s)), s = A003961(n)^2
 * Range:     u8 n <= 7, u16 n <= 47, u32 n <= 1535, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   gcd, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/next_prime.h"

static seq_t A337341_geo(seq_t q, idx_t k) {
    seq_t result = 1;
    seq_t power = 1;
    for (idx_t i = 0; i < k; i++) {
        power = power * q;
        result = result + power;
    }
    return result;
}

static seq_t A337341_A337339(idx_t n) {
    seq_t ap = 1;
    seq_t sig = 1;
    idx_t m = n;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            seq_t q = (seq_t)next_prime((uint64_t)p);
            for (idx_t i = 0; i < e; i++) ap = ap * q;
            sig = sig * A337341_geo(q, 2 * e);
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)next_prime((uint64_t)m);
        ap = ap * q;
        sig = sig * (1 + q + q * q);
    }
    seq_t s = ap * ap;
    seq_t t = (s + 1) / 2;
    seq_t g = gcd(t, sig + 1);
    return t / g;
}

seq_t a(idx_t n) {
    return A337341_A337339(n) - (seq_t)n;
}
