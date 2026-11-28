/*
 * A185079  a(n) = A064380(n) * A049417(n).
 * https://oeis.org/A185079
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A064380(n) * A049417(n), the infinitary Euler phi times
 *            the sum of infinitary divisors (computed by factoring and direct
 *            counting)
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static seq_t A064380_a(idx_t n)
{
    if (n < 2) return 0;
    idx_t primes[64];
    idx_t exps[64];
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
    if (tmp > 1) { primes[pc] = tmp; exps[pc] = 1; ++pc; }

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

static seq_t A049417_a(idx_t n)
{
    if (n < 1) return 0;
    seq_t result = 1;
    idx_t tmp = n;
    for (idx_t d = 2; d * d <= tmp; ++d) {
        if (tmp % d == 0) {
            idx_t e = 0;
            while (tmp % d == 0) { ++e; tmp /= d; }
            seq_t pw = (seq_t)d;
            seq_t term = 1;
            while (e) {
                if (e & 1) term *= (pw + 1);
                e >>= 1;
                if (e) pw = pw * pw;
            }
            result *= term;
        }
    }
    if (tmp > 1) result *= ((seq_t)tmp + 1);
    return result;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    return A064380_a(n) * A049417_a(n);
}
