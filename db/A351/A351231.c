/*
 * A351231  Denominator of A003415(n) / A276086(n), where A003415 is the
 *          arithmetic derivative and A276086 is the primorial base
 *          exp-function.
 * https://oeis.org/A351231
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy, frac, look
 * Formula:   a(n) = denominator of n'/A276086(n), A276086(n) = prod p_i^d_i over
 *            the primorial-base digits d_i of n: prod p_i^(d_i - min(d_i,
 *            v_{p_i}(n'))), n' the arithmetic derivative
 * Range:     u8 n <= 16, u16 n <= 58, u32 n <= 417, u64 n <= 2308,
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

/* (The old code factored n with the primes up to 71 only, so 5329 = 73^2 was
   taken for a prime and n' came out wrong.) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, x = N, p, P[64], Dg[64];
    U128 der = 0;
    int k, i;
    for (p = 2; p * p <= x; p++)
        if (x % p == 0) { uint64_t e = 0; while (x % p == 0) { x /= p; e++; } der += (U128)(N / p) * e; }
    if (x > 1 && N > 1) der += N / x;
    k = prim_digits(N, P, Dg);
    {
        seq_t r = 1;
        for (i = 0; i < k; i++) {
            uint64_t d = Dg[i], v = 0, e;
            U128 y = der;
            if (d == 0) continue;
            if (y == 0) v = d;
            else while (v < d && y % P[i] == 0) { y /= P[i]; v++; }
            for (e = v; e < d; e++) r *= (seq_t)P[i];
        }
        return r;
    }
}
