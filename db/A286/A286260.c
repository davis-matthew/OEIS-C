/*
 * A286260  Compound filter: a(n) = P(A001511(n), A161942(n)), where P(n,k) is
 *          sequence A000027 used as a pairing function.
 * https://oeis.org/A286260
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2)*(2 + (A001511(n)+A161942(n))^2 - A001511(n) -
 *            3*A161942(n))
 * Range:     u8 n <= 7, u16 n <= 127, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static seq_t A001511_a(idx_t n) {
    seq_t result = 1;
    while ((n & 1) == 0) {
        result++;
        n >>= 1;
    }
    return result;
}

static seq_t A161942_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    idx_t tmp = n;
    idx_t primes[32];
    size_t exps[32];
    size_t pcnt = 0;

    for (idx_t p = 2; p * p <= tmp; ++p) {
        if (tmp % p == 0) {
            size_t e = 0;
            while (tmp % p == 0) {
                tmp /= p;
                ++e;
            }
            primes[pcnt] = p;
            exps[pcnt] = e;
            ++pcnt;
        }
    }
    if (tmp > 1) {
        primes[pcnt] = tmp;
        exps[pcnt] = 1;
        ++pcnt;
    }

    seq_t sigma = (seq_t)1;
    for (size_t i = 0; i < pcnt; ++i) {
        seq_t p = (seq_t)primes[i];
        size_t e = exps[i];
        seq_t p_pow = (seq_t)1;
        for (size_t k = 0; k < e + 1; ++k) p_pow *= p;
        seq_t num = p_pow - (seq_t)1;
        seq_t den = p - (seq_t)1;
        sigma *= (num / den);
    }
    while ((sigma & (seq_t)1) == 0) sigma >>= 1;
    return sigma;
}

seq_t a(idx_t n) {
    seq_t x = A001511_a(n);
    seq_t y = A161942_a(n);
    seq_t s = x + y;
    seq_t r = s * s + (seq_t)2;
    r = r - x - y * (seq_t)3;
    return r / (seq_t)2;
}
