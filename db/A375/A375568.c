/*
 * A375568  a(n) = denominator(A006571(n)/A366450(n)) if A366450(n) != 0,
 *          otherwise 1.
 * https://oeis.org/A375568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator(A006571(n)/A366450(n)), or 1 if A366450(n) =
 *            0. Both sequences are multiplicative: A006571(p^e) =
 *            ap*A006571(p^(e-1)) - p*A006571(p^(e-2)), A006571(11^e) = 1, and
 *            A366450(p^e) = p^(e-1)*ap, where ap = p - #{(x,y) mod p : y^2+y
 *            = x^3-x^2}
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static long long A375568_ap(uint64_t p) {
    if (p == 11) return 1;
    long long *cnt = (long long *)calloc((size_t)p, sizeof(long long));
    for (uint64_t y = 0; y < p; y++) cnt[(y * y + y) % p]++;
    long long N = 0;
    for (uint64_t x = 0; x < p; x++) {
        uint64_t x2 = (x * x) % p;
        uint64_t x3 = (x2 * x) % p;
        N += cnt[(x3 + p - x2) % p];
    }
    free(cnt);
    return (long long)p - N;
}

static void A375568_pp(uint64_t p, unsigned e, long long *c, long long *b) {
    long long ap = A375568_ap(p);
    long long p2 = 1, p1 = ap;
    for (unsigned k = 2; k <= e; k++) {
        long long cur = ap * p1 - (long long)p * p2;
        p2 = p1;
        p1 = cur;
    }
    *c = (p == 11) ? 1 : p1;
    long long pw = 1;
    for (unsigned k = 1; k < e; k++) pw *= (long long)p;
    *b = pw * ap;
}

static long long A375568_gcd(long long a, long long b) {
    while (b) { long long t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    long long C = 1, B = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            long long c, b;
            A375568_pp(p, e, &c, &b);
            C *= c; B *= b;
        }
    }
    if (m > 1) {
        long long c, b;
        A375568_pp(m, 1, &c, &b);
        C *= c; B *= b;
    }
    if (B == 0 || C == 0) return (seq_t)1;
    if (B < 0) B = -B;
    if (C < 0) C = -C;
    long long g = A375568_gcd(C, B);
    return (seq_t)(B / g);
}
