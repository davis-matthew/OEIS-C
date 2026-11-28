/*
 * A279186  Maximal entry in the n-th row of A279185.
 * https://oeis.org/A279186
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007733(A002322(n)), i.e. the multiplicative order of 2
 *            modulo the odd part of the Carmichael lambda(n)
 * Range:     u8 n <= 256, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t a279186_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

static seq_t a279186_lcm_into(seq_t lam, seq_t v)
{
    seq_t g = a279186_gcd(lam, v);
    return (lam / g) * v;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t lam = 1;

    if (m % 2 == 0) {
        unsigned e = 0;
        while (m % 2 == 0) { m /= 2; e++; }
        seq_t l2;
        if (e == 1) l2 = 1;
        else if (e == 2) l2 = 2;
        else {
            l2 = 1;
            for (unsigned i = 2; i < e; i++) l2 *= 2;
        }
        lam = a279186_lcm_into(lam, l2);
    }

    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            seq_t lp = (seq_t)(p - 1);
            m /= p;
            while (m % p == 0) {
                m /= p;
                lp *= (seq_t)p;
            }
            lam = a279186_lcm_into(lam, lp);
        }
    }
    if (m > 1) lam = a279186_lcm_into(lam, (seq_t)(m - 1));

    seq_t odd = lam;
    while (odd % 2 == 0) odd /= 2;
    if (odd <= 1) return 1;

    seq_t pw = 2 % odd;
    seq_t k = 1;
    while (pw != 1) {
        pw = (pw * 2) % odd;
        k++;
    }
    return k;
}
