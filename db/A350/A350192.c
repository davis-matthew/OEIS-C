/*
 * A350192  Distinct values of A350090 in the order in which they appear.
 * https://oeis.org/A350192
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value, in order of first appearance, of
 *            A350090(m) = tau(3*m^2+3*m+1) - 1, m >= 0. Computed by a
 *            segmented sieve over m: primes p == 1 (mod 3) up to cbrt(H) via
 *            the roots of 3m^2+3m+1 mod p and mod p^2; the remaining cofactor
 *            (at most two primes) is classified only when the r...
 * Range:     u8 n <= 31, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   icbrt_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u64.h"
#include "../utils/icbrt_u64.h"

#define A350192_S ((uint64_t)1 << 18)
#define A350192_SEEN (1u << 21)

static uint64_t *A350192_P = NULL, *A350192_N1 = NULL, *A350192_N2 = NULL;
static uint64_t *A350192_Q1 = NULL, *A350192_Q2 = NULL;
static size_t A350192_np = 0, A350192_pcap = 0;
static uint64_t A350192_qb = 0;   /* all primes <= qb are loaded */
static uint64_t A350192_lo = 0;   /* next m to process */
static uint64_t *A350192_found = NULL;
static size_t A350192_fc = 0, A350192_fcap = 0;
static unsigned char A350192_seen[A350192_SEEN];
static uint64_t *A350192_prod = NULL;
static uint32_t *A350192_tau = NULL;

static uint64_t A350192_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A350192_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A350192_mulmod(r, b, m);
        b = A350192_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A350192_is_prime(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        uint64_t x = A350192_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A350192_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t A350192_first_at_least(uint64_t r, uint64_t mod, uint64_t lo)
{
    return lo + ((r + mod - lo % mod) % mod);
}

/* lift root r of 3m^2+3m+1 mod p to a root mod p^2 */
static uint64_t A350192_lift(uint64_t r, uint64_t p)
{
    uint64_t pp = p * p;
    unsigned __int128 rr = r;
    uint64_t fr = (uint64_t)((3 * rr * rr + 3 * rr + 1) % pp);
    uint64_t t = (fr / p) % p;
    uint64_t d = (6 * r + 3) % p;
    uint64_t inv = A350192_powmod(d, p - 2, p);
    uint64_t c = (p - A350192_mulmod(t, inv, p)) % p;
    return (r + c * p) % pp;
}

static void A350192_extend(uint64_t need)
{
    uint64_t nb = A350192_qb * 2;
    if (nb < need) nb = need;
    if (nb < 1024) nb = 1024;
    unsigned char *comp = (unsigned char *)calloc((size_t)nb + 1, 1);
    for (uint64_t i = 2; i * i <= nb; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= nb; j += i)
                comp[j] = 1;
    for (uint64_t p = A350192_qb + 1; p <= nb; ++p) {
        if (p < 7 || comp[p] || p % 3 != 1)
            continue;
        uint64_t w = 1;
        for (uint64_t g = 2;; ++g) {
            w = A350192_powmod(g, (p - 1) / 3, p);
            if (w != 1) break;
        }
        uint64_t s = (2 * w + 1) % p;                 /* sqrt(-3) mod p */
        uint64_t inv6 = A350192_powmod(6, p - 2, p);
        uint64_t r1 = A350192_mulmod((s + p - 3) % p, inv6, p);
        uint64_t r2 = p - 1 - r1;
        uint64_t R1 = A350192_lift(r1, p), R2 = A350192_lift(r2, p);
        if (A350192_np == A350192_pcap) {
            A350192_pcap = A350192_pcap ? 2 * A350192_pcap : 4096;
            A350192_P  = (uint64_t *)realloc(A350192_P,  A350192_pcap * sizeof(uint64_t));
            A350192_N1 = (uint64_t *)realloc(A350192_N1, A350192_pcap * sizeof(uint64_t));
            A350192_N2 = (uint64_t *)realloc(A350192_N2, A350192_pcap * sizeof(uint64_t));
            A350192_Q1 = (uint64_t *)realloc(A350192_Q1, A350192_pcap * sizeof(uint64_t));
            A350192_Q2 = (uint64_t *)realloc(A350192_Q2, A350192_pcap * sizeof(uint64_t));
        }
        size_t k = A350192_np++;
        A350192_P[k]  = p;
        A350192_N1[k] = A350192_first_at_least(r1, p, A350192_lo);
        A350192_N2[k] = A350192_first_at_least(r2, p, A350192_lo);
        A350192_Q1[k] = A350192_first_at_least(R1, p * p, A350192_lo);
        A350192_Q2[k] = A350192_first_at_least(R2, p * p, A350192_lo);
    }
    free(comp);
    A350192_qb = nb;
}

static void A350192_record(uint64_t d)
{
    if (d < A350192_SEEN) {
        if (A350192_seen[d]) return;
        A350192_seen[d] = 1;
    } else {
        for (size_t i = 0; i < A350192_fc; ++i)
            if (A350192_found[i] == d - 1) return;
    }
    if (A350192_fc == A350192_fcap) {
        A350192_fcap = A350192_fcap ? 2 * A350192_fcap : 256;
        A350192_found = (uint64_t *)realloc(A350192_found, A350192_fcap * sizeof(uint64_t));
    }
    A350192_found[A350192_fc++] = d - 1;
}

static bool A350192_is_seen(uint64_t d)
{
    return d < A350192_SEEN && A350192_seen[d];
}

static void A350192_level2(uint64_t start, uint64_t p, uint64_t lo, uint64_t *next)
{
    uint64_t pp = p * p;
    uint64_t j = start - lo;
    for (; j < A350192_S; j += pp) {
        uint64_t m = lo + j;
        uint64_t H = 3 * m * m + 3 * m + 1;
        uint64_t x = H / pp, pe = p;
        uint32_t e = 2;
        while (x % p == 0) { x /= p; pe *= p; ++e; }
        A350192_prod[j] *= pe;
        A350192_tau[j] = A350192_tau[j] / 2 * (e + 1);
    }
    *next = lo + j;
}

static void A350192_segment(void)
{
    uint64_t lo = A350192_lo, hi = lo + A350192_S;
    uint64_t mxm = hi - 1;
    uint64_t Hmax = 3 * mxm * mxm + 3 * mxm + 1;
    uint64_t need = icbrt_u64(Hmax) + 1;
    if (need > A350192_qb)
        A350192_extend(need);
    if (!A350192_prod) {
        A350192_prod = (uint64_t *)malloc(A350192_S * sizeof(uint64_t));
        A350192_tau  = (uint32_t *)malloc(A350192_S * sizeof(uint32_t));
    }
    uint64_t *prod = A350192_prod;
    uint32_t *tau = A350192_tau;
    for (uint64_t j = 0; j < A350192_S; ++j) { prod[j] = 1; tau[j] = 1; }

    /* level 1: p | H */
    for (size_t k = 0; k < A350192_np; ++k) {
        uint64_t p = A350192_P[k], j;
        for (j = A350192_N1[k] - lo; j < A350192_S; j += p) { prod[j] *= p; tau[j] <<= 1; }
        A350192_N1[k] = lo + j;
        for (j = A350192_N2[k] - lo; j < A350192_S; j += p) { prod[j] *= p; tau[j] <<= 1; }
        A350192_N2[k] = lo + j;
    }
    /* level 2: p^2 | H, exact exponent by division (rare) */
    for (size_t k = 0; k < A350192_np; ++k) {
        uint64_t p = A350192_P[k];
        A350192_level2(A350192_Q1[k], p, lo, &A350192_Q1[k]);
        A350192_level2(A350192_Q2[k], p, lo, &A350192_Q2[k]);
    }

    uint64_t qb2 = A350192_qb * A350192_qb;
    uint64_t H = 3 * lo * lo + 3 * lo + 1;
    for (uint64_t j = 0; j < A350192_S; ++j) {
        uint64_t m = lo + j;
        uint64_t t = tau[j], d;
        if (prod[j] == H) {
            d = t;
        } else if (A350192_is_seen(2 * t) && A350192_is_seen(3 * t) && A350192_is_seen(4 * t)) {
            H += 6 * (m + 1);
            continue;
        } else {
            uint64_t r = H / prod[j];   /* product of at most two primes > qb */
            uint64_t s = isqrt_u64(r);
            if (s * s == r) d = 3 * t;
            else if (r <= qb2) d = 2 * t;
            else d = A350192_is_prime(r) ? 2 * t : 4 * t;
        }
        A350192_record(d);
        H += 6 * (m + 1);
    }
    A350192_lo = hi;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while ((uint64_t)A350192_fc < (uint64_t)n)
        A350192_segment();
    return (seq_t)A350192_found[n - 1];
}
