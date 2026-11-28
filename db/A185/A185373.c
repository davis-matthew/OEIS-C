/*
 * A185373  The numerator of the fraction |n^2/A049417(n)-A064380(n)|.
 * https://oeis.org/A185373
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, frac, less
 * Formula:   a(n) = numerator of |n^2/A049417(n) - A064380(n)| = |n^2 -
 *            A064380(n)*A049417(n)| / gcd(|n^2 - A064380(n)*A049417(n)|,
 *            A049417(n))
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static seq_t A049417_a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t m = (uint64_t)n;
    uint64_t pr[64], ex[64];
    size_t cnt;
    factor_u64(m, pr, ex, &cnt);
    seq_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t e = ex[i];
        seq_t term = 1;
        uint64_t bit = 1;
        while (e) {
            if (e & 1ULL) {
                seq_t pw = 1;
                for (uint64_t j = 0; j < bit; ++j)
                    pw *= (seq_t)pr[i];
                term *= (pw + (seq_t)1);
            }
            e >>= 1;
            bit <<= 1;
        }
        result *= term;
    }
    return result;
}

static seq_t A064380_a(idx_t n)
{
    if (n < 2) return 0;
    idx_t primes[16];
    idx_t exps[16];
    size_t pc = 0;
    idx_t tmp = n;
    for (idx_t d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            idx_t e = 0;
            while (tmp % d == 0) { ++e; tmp /= d; }
            primes[pc] = d;
            exps[pc] = e;
            ++pc;
        }
    }
    if (tmp > 1) {
        primes[pc] = tmp;
        exps[pc] = 1;
        ++pc;
    }
    seq_t count = 0;
    for (idx_t k = 1; k < n; ++k) {
        bool ok = true;
        for (size_t i = 0; i < pc && ok; ++i) {
            idx_t p = primes[i];
            idx_t eN = exps[i];
            idx_t f = 0;
            idx_t tk = k;
            while (tk % p == 0) { ++f; tk /= p; }
            if ((f & eN) != 0) ok = false;
        }
        if (ok) ++count;
    }
    return count;
}

static seq_t A185373_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    seq_t S = A049417_a(n);
    seq_t P = A064380_a(n);
    seq_t n2 = (seq_t)n * (seq_t)n;
    seq_t ps = P * S;
    seq_t d = (n2 >= ps) ? (n2 - ps) : (ps - n2);
    if (d == 0) return 0;
    seq_t g = A185373_gcd(d, S);
    return d / g;
}
