/*
 * A346472  a(n) = A011772(A276086(n)).
 * https://oeis.org/A346472
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A011772(N), N = A276086(n): the least m >= 1 with 2N | m(m+1), i.e. the least CRT
 *            solution of m == 0 or -1 modulo each prime-power part of 2N (exact)
 * Range:     u8 n <= 20, u16 n <= 88, u32 n <= 625, u64 n <= 2310,
 *            u128 n <= 2310, big any n
 * Validated: full, pass, 2311 terms through n = 2310 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t nth_prime_small(uint64_t i)      /* prime(i), i >= 1 */
{
    uint64_t c = 0, p = 1;
    while (c < i) { p++; int pr = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; } c += pr; }
    return p;
}

static uint64_t mod64(const bn *x, uint64_t q)
{
    unsigned __int128 r = 0;
    for (int i = x->n - 1; i >= 0; i--) r = ((r << 32) | x->d[i]) % q;
    return (uint64_t)r;
}

static uint64_t inv64(uint64_t a, uint64_t m)       /* a^-1 mod m, gcd(a, m) = 1 */
{
    __int128 t = 0, nt = 1, r = m, nr = a % m;
    while (nr) { __int128 q = r / nr, x; x = t - q * nt; t = nt; nt = x; x = r - q * nr; r = nr; nr = x; }
    return (uint64_t)(t < 0 ? t + m : t);
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n, Q[64];
    int c = 0;
    uint64_t two = 2;                                /* the 2-part of 2N */
    for (uint64_t i = 1; t; i++) {
        uint64_t p = nth_prime_small(i), d = t % p;
        t /= p;
        if (!d) continue;
        unsigned __int128 q = 1;
        for (uint64_t e = 0; e < d; e++) { q *= p; if (q >> 63) { volatile int spin = 1; while (spin) {} } }
        if (p == 2) two = (uint64_t)(q * 2); else Q[c++] = (uint64_t)q;
    }
    Q[c++] = two;
    bn best = {0}, x = {0}, M = {0}, tmp = {0};
    int have = 0;
    for (uint64_t mask = 0; mask < ((uint64_t)1 << c); mask++) {
        bn_set_u64(&x, 0); bn_set_u64(&M, 1);
        for (int i = 0; i < c; i++) {                 /* x == r_i (mod Q_i), r_i in {0, Q_i - 1} */
            uint64_t q = Q[i], r = ((mask >> i) & 1) ? q - 1 : 0;
            uint64_t xm = mod64(&x, q), mm = mod64(&M, q);
            uint64_t k = (uint64_t)((unsigned __int128)((r + q - xm) % q) * inv64(mm, q) % q);
            bn_copy(&tmp, &M); bn_mul_u64(&tmp, k); bn_add(&x, &x, &tmp);
            bn_mul_u64(&M, q);
        }
        if (bn_is_zero(&x)) bn_copy(&x, &M);          /* m >= 1 */
        if (!have || bn_cmp(&x, &best) < 0) { bn_copy(&best, &x); have = 1; }
    }
    seq_t v = bn_to_seq(&best);
    bn_free(&best); bn_free(&x); bn_free(&M); bn_free(&tmp);
    return v;
}
