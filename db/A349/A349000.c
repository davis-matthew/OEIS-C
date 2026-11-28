/*
 * A349000  a(n) = A323166(A276086(n)), where A323166(n) = gcd(n, usigma(n)),
 *          usigma (A034448) is multiplicative with a(p^e) = (p^e)+1, and
 *          A276086 gives the prime product form of primorial base expansion
 *          of n.
 * https://oeis.org/A349000
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   with m = A276086(n) = prod p_i^d_i (primorial-base digits d_i of
 *            n), a(n) = gcd(m, usigma(m)) = prod p_i^min(d_i, v_{p_i}(usigma(m))),
 *            usigma(m) = prod (p_j^d_j + 1); each valuation from usigma(m) mod
 *            p_i^d_i, so m itself is never formed
 * Range:     u8 n <= 51, u16 n <= 2392, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
typedef unsigned __int128 U128;

/* primorial-base digits of n: n = sum d_i * (p_1 ... p_{i-1}), 0 <= d_i < p_i */
static int prim_digits(uint64_t n, uint64_t *P, uint64_t *Dg)
{
    int k = 0;
    uint64_t p = 2;
    while (n > 0) {
        uint64_t q;
        P[k] = p; Dg[k] = n % p; n /= p; k++;
        for (q = p + 1;; q++) {                /* next prime */
            uint64_t r;
            for (r = 2; r * r <= q && q % r; r++) ;
            if (r * r > q) break;
        }
        p = q;
    }
    return k;
}

static U128 powmod128(U128 b, uint64_t e, U128 m)   /* m < 2^63 here */
{
    U128 r = 1 % m;
    b %= m;
    while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; }
    return r;
}

/* v_p(x), capped at cap, from x mod p^cap */
static uint64_t vp_cap(U128 x, uint64_t p, uint64_t cap)
{
    uint64_t v = 0;
    if (x == 0) return cap;
    while (v < cap && x % p == 0) { x /= p; v++; }
    return v;
}

/* (The old code formed m and factored it as a 64-bit number, which it is
   not once n >= 2309: a(2309) = 750.) */
seq_t a(idx_t n)
{
    uint64_t P[64], Dg[64];
    int k = prim_digits((uint64_t)n, P, Dg), i, j;
    seq_t r = 1;
    for (i = 0; i < k; i++) {
        uint64_t d = Dg[i], v, e, t;
        U128 M = 1, u = 1;
        if (d == 0) continue;
        for (t = 0; t < d; t++) M *= P[i];             /* p^d < 2^63 for n < 10^9 */
        for (j = 0; j < k; j++)
            if (Dg[j]) u = u * ((powmod128(P[j], Dg[j], M) + 1) % M) % M;
        v = vp_cap(u, P[i], d);
        for (e = 0; e < v; e++) r *= (seq_t)P[i];
    }
    return r;
}
