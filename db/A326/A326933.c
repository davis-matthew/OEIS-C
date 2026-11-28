/*
 * A326933  Number of nonconstant irreducible polynomial divisors of the n-th
 *          polynomial given in A326926.
 * https://oeis.org/A326933
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   with N=n+1, a(n) = Sum_{d|N, d>1} phi(d)/|H_d|, where H_d is the
 *            image of a -> a*chi(a) mod d over units a mod lcm(d,6),
 *            chi(a)=+1 if a==1 (mod 6), else -1. Derivation: row n of A326926
 *            is proportional to ((x-conj(w))^N - (x-w)^N), whose roots are
 *            (2x-1)=sqrt(3)*cot(Pi*j/N); each divisor d of N c...
 * Range:     u8 n <= 2048, u16 n <= 2048, u32 n <= 2048, u64 n <= 2048,
 *            u128 n <= 2048, big any n
 * Validated: full, pass, 2049 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t A326933_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n + 1;
    seq_t total = 0;
    for (uint64_t d = 2; d <= N; ++d) {
        if (N % d) continue;
        uint64_t m = d / A326933_gcd(d, 6) * 6;
        char *mark = (char *)calloc((size_t)d, 1);
        if (!mark) return total;
        uint64_t cnt = 0, phi = 0;
        for (uint64_t u = 1; u < d; ++u)
            if (A326933_gcd(u, d) == 1) ++phi;
        if (d == 1) phi = 1;
        for (uint64_t x = 1; x <= m; ++x) {
            if (A326933_gcd(x, m) != 1) continue;
            uint64_t r = x % d;
            if (x % 6 != 1) r = (d - r) % d;
            if (!mark[r]) { mark[r] = 1; ++cnt; }
        }
        free(mark);
        total += (seq_t)(phi / cnt);
    }
    return total;
}
