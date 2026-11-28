/*
 * A349261  a(n) is the least number k such that A349258(k) = A349258(k+1) =
 *          n.
 * https://oeis.org/A349261
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. a(n) is the least k with A349258(k) = A349258(k+1) = n,
 *            where A349258(m) = Sum_{p^e || m} (2^popcount(e) - 1) <=
 *            bigomega(m). One of k, k+1 is odd. The code lists every odd m <=
 *            B with A349258(m) = n by a depth-first search over prime
 *            factorizations, checks the even neighbors m-1 and m+1,...
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 11, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 13 (2026-11-21)
 * Helpers:   is_prime_u64, is_square_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/is_square_u64.h"
#include "../utils/isqrt_u64.h"

#define A349261_MAXN 64

static uint32_t *A349261_pr = NULL;
static size_t A349261_npr = 0;
static uint64_t A349261_prmax = 0;

static uint64_t A349261_memo[A349261_MAXN];
static bool A349261_have[A349261_MAXN];

static uint64_t A349261_L;      /* odd m range: m <= L = B+1 */
static uint64_t A349261_B;
static unsigned A349261_n;
static uint64_t A349261_best;

static void A349261_ensure_primes(uint64_t P)
{
    if (P <= A349261_prmax) return;
    if (P < 2 * A349261_prmax) P = 2 * A349261_prmax;
    if (P < 1000) P = 1000;
    unsigned char *s = (unsigned char *)calloc((size_t)P + 1, 1);
    free(A349261_pr);
    size_t cap = 1024;
    A349261_pr = (uint32_t *)malloc(sizeof(uint32_t) * cap);
    A349261_npr = 0;
    for (uint64_t i = 2; i <= P; ++i) {
        if (!s[i]) {
            if (A349261_npr == cap) {
                cap *= 2;
                A349261_pr = (uint32_t *)realloc(A349261_pr, sizeof(uint32_t) * cap);
            }
            A349261_pr[A349261_npr++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= P; j += i) s[j] = 1;
        }
    }
    free(s);
    A349261_prmax = P;
}

/* true iff p^r > x */
static bool A349261_pow_exceeds(uint64_t p, unsigned r, uint64_t x)
{
    uint64_t pw = 1;
    for (unsigned j = 0; j < r; ++j) {
        if (pw > x / p) return true;
        pw *= p;
    }
    return pw > x;
}

/* x = q^(2^j) for a prime q? */
static bool A349261_primepow2(uint64_t x)
{
    while (x > 3 && is_square_u64(x)) x = isqrt_u64(x);
    return x >= 2 && is_prime_u64(x);
}

/* does A349258(x) == n ? */
static bool A349261_check(uint64_t x, unsigned n)
{
    unsigned r = n;
    for (size_t i = 0; i < A349261_npr; ++i) {
        uint64_t p = A349261_pr[i];
        if (x == 1) return r == 0;
        if (r == 0) return false;
        if (r == 1) return A349261_primepow2(x);
        if (A349261_pow_exceeds(p, r, x)) return false;
        if (x % p == 0) {
            unsigned e = 0;
            while (x % p == 0) { x /= p; ++e; }
            unsigned c = (1u << __builtin_popcount(e)) - 1;
            if (c > r) return false;
            r -= c;
        }
    }
    return false;
}

static void A349261_leaf(uint64_t m)
{
    if (m >= 3 && m - 1 < A349261_best && A349261_check(m - 1, A349261_n))
        A349261_best = m - 1;
    if (m <= A349261_B && m < A349261_best && A349261_check(m + 1, A349261_n))
        A349261_best = m;
}

static void A349261_dfs(uint64_t cur, size_t idx, unsigned r)
{
    uint64_t lim = A349261_L / cur;
    for (size_t i = idx; i < A349261_npr; ++i) {
        uint64_t p = A349261_pr[i];
        if (A349261_pow_exceeds(p, r, lim)) break;
        uint64_t pe = p;
        unsigned e = 1;
        for (;;) {
            unsigned c = (1u << __builtin_popcount(e)) - 1;
            if (c == r) A349261_leaf(cur * pe);
            else if (c < r) A349261_dfs(cur * pe, i + 1, r - c);
            if (pe > lim / p) break;
            pe *= p;
            ++e;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1 || n >= A349261_MAXN) return (seq_t)0;
    if (A349261_have[n]) return (seq_t)A349261_memo[n];
    uint64_t B = 64;
    for (;;) {
        uint64_t L = B + 1;
        /* prime bound: max(L / 3^(n-1), sqrt(L)) */
        uint64_t q = L;
        for (idx_t j = 1; j < n && q > 0; ++j) q /= 3;
        uint64_t s = isqrt_u64(L) + 2;
        uint64_t P = (q > s ? q : s) + 2;
        A349261_ensure_primes(P);
        A349261_B = B;
        A349261_L = L;
        A349261_n = (unsigned)n;
        A349261_best = UINT64_MAX;
        A349261_dfs(1, 1, (unsigned)n);   /* odd numbers: primes from 3 */
        if (A349261_best != UINT64_MAX) {
            A349261_memo[n] = A349261_best;
            A349261_have[n] = true;
            return (seq_t)A349261_best;
        }
        if (B > ((uint64_t)1 << 60)) return (seq_t)0;
        B *= 4;
    }
}
