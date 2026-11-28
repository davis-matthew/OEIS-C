/*
 * A173331  Second of two intermediate sequences for integral solution of
 *          A002144(n)=x^2+y^2.
 * https://oeis.org/A173331
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A173330(n) * (2k)! mod p, p = 4k+1 = A002144(n),
 *            A173330(n) = C(2k,k)/2 mod p; p found by trial division search
 * Range:     u8 n <= 24, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A173331_isprime(uint64_t p) {
    if (p < 2) return false;
    if (p % 2 == 0) return p == 2;
    for (uint64_t i = 3; i * i <= p; i += 2)
        if (p % i == 0) return false;
    return true;
}

static seq_t A173331_mul(seq_t a, seq_t b, seq_t m) {
    return (a % m) * (b % m) % m;
}

static seq_t A173331_pow(seq_t b, uint64_t e, seq_t m) {
    seq_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A173331_mul(r, b, m);
        b = A173331_mul(b, b, m);
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    uint64_t p = 1;
    while (count < n) {
        p += 4;
        if (A173331_isprime(p)) count++;
    }
    seq_t mod = (seq_t)p;
    uint64_t k = (p - 1) / 4;

    seq_t kf = 1;   /* k! mod p */
    seq_t f = 1;    /* (2k)! mod p */
    for (uint64_t i = 1; i <= 2 * k; i++) {
        f = A173331_mul(f, (seq_t)i, mod);
        if (i == k) kf = f;
    }
    /* C(2k,k)/2 = f / (2 * k!^2) */
    seq_t den = A173331_mul(A173331_mul(kf, kf, mod), (seq_t)2, mod);
    seq_t inv = A173331_pow(den, p - 2, mod);
    seq_t a173330 = A173331_mul(f, inv, mod);
    return A173331_mul(a173330, f, mod);
}
