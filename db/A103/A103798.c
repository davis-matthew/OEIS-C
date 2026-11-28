/*
 * A103798  Integers k such that A019565(k)-1 and A019565(k)+1 are both
 *          primes.
 * https://oeis.org/A103798
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search over k == 3 (mod 4) (so 6 | A019565(k)), keeping k when
 *            A019565(k)-1 and A019565(k)+1 are both prime; A019565(k) =
 *            Product_{bit i of k set} prime(i+1), computed in 128-bit
 *            integers with a small-prime sieve and Montgomery Miller-Rabin
 * Range:     u8 n <= 17, u16 n <= 647, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 A103798_u128;

static const uint32_t A103798_pr[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static void A103798_mul256(A103798_u128 a, A103798_u128 b,
                           A103798_u128 *hi, A103798_u128 *lo)
{
    uint64_t a0 = (uint64_t)a, a1 = (uint64_t)(a >> 64);
    uint64_t b0 = (uint64_t)b, b1 = (uint64_t)(b >> 64);
    A103798_u128 p00 = (A103798_u128)a0 * b0;
    A103798_u128 p01 = (A103798_u128)a0 * b1;
    A103798_u128 p10 = (A103798_u128)a1 * b0;
    A103798_u128 p11 = (A103798_u128)a1 * b1;
    A103798_u128 mid = (p00 >> 64) + (uint64_t)p01 + (uint64_t)p10;
    *lo = (mid << 64) | (uint64_t)p00;
    *hi = p11 + (p01 >> 64) + (p10 >> 64) + (mid >> 64);
}

/* Montgomery product a*b*R^-1 mod N, R = 2^128, N odd < 2^127 */
static A103798_u128 A103798_mmul(A103798_u128 a, A103798_u128 b,
                                 A103798_u128 N, A103798_u128 ninv)
{
    A103798_u128 hi, lo, mh, ml, m, t;
    A103798_mul256(a, b, &hi, &lo);
    m = lo * ninv;
    A103798_mul256(m, N, &mh, &ml);
    t = hi + mh + (lo != 0 ? 1 : 0);
    if (t >= N) t -= N;
    return t;
}

/* SHARED_HELPER: Miller-Rabin primality test for 128-bit n (< 2^127) via Montgomery arithmetic */
static bool A103798_isprime(A103798_u128 n)
{
    static const uint32_t bases[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    A103798_u128 x, ninv, one, mone, r2, d;
    int s, i, j;
    if (n < 2) return false;
    if (n < 4) return true;
    if ((n & 1) == 0) return false;
    if (n < 64) {
        for (i = 0; i < 16; i++) if (n == bases[i]) return true;
        for (i = 0; i < 16; i++) if (n % bases[i] == 0) return false;
        return true;
    }
    x = n;
    for (i = 0; i < 7; i++) x *= (A103798_u128)2 - n * x;
    ninv = (A103798_u128)0 - x;
    one = ((A103798_u128)0 - n) % n;           /* R mod n */
    r2 = one;
    for (i = 0; i < 128; i++) { r2 <<= 1; if (r2 >= n) r2 -= n; }
    mone = n - one;
    d = n - 1; s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < 16; i++) {
        A103798_u128 a = bases[i], base, res, e;
        if (a % n == 0) continue;
        base = A103798_mmul(a, r2, n, ninv);
        res = one; e = d;
        while (e) {
            if (e & 1) res = A103798_mmul(res, base, n, ninv);
            base = A103798_mmul(base, base, n, ninv);
            e >>= 1;
        }
        if (res == one || res == mone) continue;
        for (j = 1; j < s; j++) {
            res = A103798_mmul(res, res, n, ninv);
            if (res == mone) break;
        }
        if (j >= s) return false;
    }
    return true;
}

/* sieve groups: products of small primes fitting in uint64 */
#define A103798_SP_MAX 400
static uint32_t A103798_sp[100];
static int A103798_nsp = 0;
static uint64_t A103798_gm[40];
static int A103798_gs[41];
static int A103798_ng = 0;

static void A103798_init_sieve(void)
{
    int p, q, i;
    uint64_t m;
    A103798_nsp = 0;
    for (p = 5; p <= A103798_SP_MAX; p++) {
        bool ip = true;
        for (q = 2; q * q <= p; q++) if (p % q == 0) { ip = false; break; }
        if (ip) A103798_sp[A103798_nsp++] = (uint32_t)p;
    }
    A103798_ng = 0;
    m = 1;
    A103798_gs[0] = 0;
    for (i = 0; i < A103798_nsp; i++) {
        uint64_t p64 = A103798_sp[i];
        if (m > UINT64_MAX / p64) {
            A103798_gm[A103798_ng++] = m;
            A103798_gs[A103798_ng] = i;
            m = 1;
        }
        m *= p64;
    }
    A103798_gm[A103798_ng++] = m;
    A103798_gs[A103798_ng] = A103798_nsp;
}

static idx_t *A103798_terms = NULL;
static size_t A103798_cnt = 0, A103798_cap = 0;
static idx_t A103798_next = 3;   /* next k == 3 (mod 4) to test */

seq_t a(idx_t n)
{
    if (A103798_nsp == 0) A103798_init_sieve();
    while (A103798_cnt < (size_t)n) {
        idx_t k = A103798_next, t;
        A103798_u128 v = 1;
        unsigned bit = 0;
        bool ok = true;
        if (k >= ((idx_t)1 << 25)) return (seq_t)0;  /* beyond 128-bit range */
        A103798_next += 4;
        t = k;
        while (t) {
            if (t & 1) v *= (A103798_u128)A103798_pr[bit];
            t >>= 1; ++bit;
        }
        if (v > (A103798_u128)(A103798_SP_MAX + 1)) {
            int g, i;
            for (g = 0; g < A103798_ng && ok; g++) {
                uint64_t r = (uint64_t)(v % A103798_gm[g]);
                for (i = A103798_gs[g]; i < A103798_gs[g + 1]; i++) {
                    uint32_t p = A103798_sp[i];
                    uint32_t rp = (uint32_t)(r % p);
                    if (rp == 1 || rp == p - 1) { ok = false; break; }
                }
            }
        }
        if (!ok) continue;
        if (!A103798_isprime(v - 1) || !A103798_isprime(v + 1)) continue;
        if (A103798_cnt == A103798_cap) {
            size_t nc = A103798_cap ? A103798_cap * 2 : 1024;
            idx_t *nt = (idx_t *)realloc(A103798_terms, nc * sizeof(idx_t));
            if (!nt) return (seq_t)0;
            A103798_terms = nt;
            A103798_cap = nc;
        }
        A103798_terms[A103798_cnt++] = k;
    }
    return (seq_t)A103798_terms[n - 1];
}
