/*
 * A226306  Denominator of Product_{d|n} b(d)^Moebius(n/d), where b() =
 *          A100371().
 * https://oeis.org/A226306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of Product_{d|n} (2^phi(d)-1)^mu(n/d);
 *            computed via cyclotomic factorization 2^phi(d)-1 =
 *            Prod_{k|phi(d)} Phi_k(2), net exponents per k, and cancelling
 *            shared small primes p (p | Phi_{m*p^j}(2), m = ord_p(2))
 * Range:     u8 n <= 83, u16 n <= 167, u32 n <= 335, u64 n <= 659,
 *            u128 n <= 1319, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   mem, mobius_idx, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/totient_u64.h"
#include "../utils/mobius_idx.h"

/* Phi_k(2) evaluated in seq_t (exact when it fits; wraps otherwise) */
static seq_t A226306_phi_at2(uint64_t k)
{
    uint64_t ps[16];
    int np = 0;
    uint64_t t = k, r = 1;
    for (uint64_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            ps[np++] = p;
            r *= p;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) { ps[np++] = t; r *= t; }
    if (r == 1) return (seq_t)1;
    size_t L = 1;
    {
        uint64_t ph = 1;
        for (int i = 0; i < np; i++) ph *= (ps[i] - 1);
        L = (size_t)ph + 1;
    }
    uint64_t *c = (uint64_t *)calloc(L, sizeof(uint64_t));
    c[0] = 1;
    for (unsigned mask = 0; mask < (1u << np); mask++) {
        uint64_t d = 1;
        int bits = 0;
        for (int i = 0; i < np; i++)
            if (mask & (1u << i)) { d *= ps[i]; bits++; }
        int mu_odd = (np - bits) & 1; /* mu(r/d) = -1 if odd */
        if (!mu_odd) {
            /* multiply by (1 - x^d) */
            for (size_t i = L; i-- > 0;) {
                if (i >= d) c[i] -= c[i - d];
            }
        } else {
            /* divide by (1 - x^d) */
            for (size_t i = (size_t)d; i < L; i++) c[i] += c[i - d];
        }
    }
    seq_t y = 1;
    for (uint64_t i = 0; i < k / r; i++) y = y * 2;
    seq_t val = 0;
    for (size_t i = L; i-- > 0;) {
        long long co = (long long)c[i];
        val = val * y;
        if (co >= 0) val += (seq_t)co;
        else val -= (seq_t)(-co);
    }
    free(c);
    return val;
}

static uint64_t A226306_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A226306_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A226306_mulmod(r, b, m);
        b = A226306_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    long long *e = (long long *)calloc(N + 2, sizeof(long long));
    for (uint64_t d = 1; d <= n; d++) {
        if (n % d) continue;
        int mu = mobius_idx((idx_t)(n / d));
        if (mu == 0) continue;
        uint64_t ph = totient_u64(d);
        for (uint64_t k = 1; k <= ph; k++)
            if (ph % k == 0) e[k] += mu;
    }
    seq_t *rem = mem_new(seq_t, N + 2);
    for (size_t i = 0; i <= N; i++) rem[i] = (seq_t)1;

    seq_t D = (seq_t)1;
    for (uint64_t p = 3; p <= n; p++) {
        bool pr = true;
        for (uint64_t q = 2; q * q <= p; q++)
            if (p % q == 0) { pr = false; break; }
        if (!pr) continue;
        uint64_t m = 1, x = 2 % p;
        while (x != 1) { x = (x * 2) % p; m++; }
        if (m * p > n) continue;
        /* valuation of p in 2^m - 1 */
        int tv = 1;
        uint64_t pw = p * p;
        while (tv < 20) {
            if (A226306_powmod(2, m, pw) == 1) {
                tv++;
                if (pw > ((uint64_t)1 << 62) / p) break;
                pw *= p;
            } else break;
        }
        long long v = (long long)tv * e[m];
        for (int i = 0; i < tv; i++) rem[m] = rem[m] * (seq_t)p;
        uint64_t k = m * p;
        while (k <= n) {
            v += e[k];
            rem[k] = rem[k] * (seq_t)p;
            if (k > n / p) break;
            k *= p;
        }
        for (long long i = 0; i < -v; i++) D = D * (seq_t)p;
    }
    for (uint64_t k = 1; k <= n; k++) {
        if (e[k] < 0) {
            seq_t R = A226306_phi_at2(k) / rem[k];
            for (long long i = 0; i < -e[k]; i++) D = D * R;
        }
    }
    mem_free(rem);
    free(e);
    return D;
}
