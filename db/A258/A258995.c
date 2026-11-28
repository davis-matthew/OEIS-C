/*
 * A258995  Third pi-based antiderivative of n: the least m such that
 *          A258851^3(m) equals n.
 * https://oeis.org/A258995
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min { m >= 0 : A258851^3(m) = n }, found by scanning m =
 *            0,1,2,... in increasing order and computing the third pi-based
 *            derivative d(x) = x * Sum_{p^e || x} e*pi(p)/p of each m (pi
 *            from a growable compact sieve)
 * Range:     u8 n <= 8, u16 n <= 173, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   popcount
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/popcount.h"

#define A258995_NB 65536u
#define A258995_MAXM ((uint64_t)1 << 25)
#define A258995_MAXS ((uint64_t)1 << 32)

static uint32_t A258995_best[A258995_NB]; /* m+1, 0 = not found yet */
static uint64_t A258995_scanned = 0;      /* all m < scanned processed */

static uint64_t *A258995_bits = NULL;     /* bit x set <=> x prime, x <= S */
static uint32_t *A258995_cnt = NULL;      /* primes below word start */
static uint64_t A258995_S = 0;
static uint32_t *A258995_sp = NULL;       /* primes <= isqrt(S)+1 */
static size_t A258995_spc = 0;

static void A258995_build(uint64_t S)
{
    size_t words = (size_t)(S / 64) + 1;
    uint64_t *bits = (uint64_t *)malloc(words * sizeof(uint64_t));
    uint32_t *cnt = (uint32_t *)malloc(words * sizeof(uint32_t));
    uint64_t i, j, r;
    size_t w;
    uint32_t acc = 0;
    if (!bits || !cnt) { free(bits); free(cnt); return; }
    for (w = 0; w < words; w++) bits[w] = ~(uint64_t)0;
    bits[0] &= ~(uint64_t)3; /* 0,1 not prime */
    for (i = (S | 63) + 1; i < (uint64_t)words * 64; i++) /* clear beyond S */
        bits[i >> 6] &= ~((uint64_t)1 << (i & 63));
    for (i = S + 1; i <= (S | 63); i++)
        bits[i >> 6] &= ~((uint64_t)1 << (i & 63));
    for (i = 2; i * i <= S; i++)
        if ((bits[i >> 6] >> (i & 63)) & 1)
            for (j = i * i; j <= S; j += i)
                bits[j >> 6] &= ~((uint64_t)1 << (j & 63));
    for (w = 0; w < words; w++) {
        cnt[w] = acc;
        acc += (uint32_t)popcount(bits[w]);
    }
    r = 1;
    while ((r + 1) * (r + 1) <= S) r++;
    r++;
    if (r > S) r = S;
    free(A258995_sp);
    A258995_sp = (uint32_t *)malloc(((size_t)r / 2 + 16) * sizeof(uint32_t));
    A258995_spc = 0;
    for (i = 2; i <= r; i++)
        if ((bits[i >> 6] >> (i & 63)) & 1)
            A258995_sp[A258995_spc++] = (uint32_t)i;
    free(A258995_bits);
    free(A258995_cnt);
    A258995_bits = bits;
    A258995_cnt = cnt;
    A258995_S = S;
}

static bool A258995_ensure(uint64_t x)
{
    if (x <= A258995_S) return true;
    if (x > A258995_MAXS) return false;
    {
        uint64_t ns = A258995_S ? A258995_S : 65536;
        while (ns < x) ns *= 2;
        if (ns > A258995_MAXS) ns = A258995_MAXS;
        A258995_build(ns);
    }
    return x <= A258995_S;
}

static uint64_t A258995_pi(uint64_t x)
{
    uint64_t mask = ((uint64_t)2 << (x & 63)) - 1;
    return (uint64_t)A258995_cnt[x >> 6] +
           (uint64_t)popcount(A258995_bits[x >> 6] & mask);
}

/* pi-based derivative; requires x <= S */
static uint64_t A258995_der(uint64_t x)
{
    uint64_t orig = x, sum = 0;
    size_t i;
    if (x <= 1) return 0;
    for (i = 0; i < A258995_spc; i++) {
        uint64_t p = A258995_sp[i];
        if (p * p > x) break;
        if (x % p == 0) {
            uint64_t e = 0, pw = 1;
            while (x % p == 0) { x /= p; e++; pw *= p; }
            sum += e * (orig / pw) * (pw / p) * (uint64_t)(i + 1);
        }
    }
    if (x > 1) sum += (orig / x) * A258995_pi(x);
    return sum;
}

seq_t a(idx_t n)
{
    if (n >= A258995_NB) return (seq_t)0;
    while (A258995_best[n] == 0 && A258995_scanned < A258995_MAXM) {
        uint64_t m = A258995_scanned, v1, v2, v3;
        A258995_scanned++;
        if (!A258995_ensure(m)) break;
        v1 = A258995_der(m);
        if (!A258995_ensure(v1)) continue;
        v2 = A258995_der(v1);
        if (!A258995_ensure(v2)) continue;
        v3 = A258995_der(v2);
        if (v3 < A258995_NB && A258995_best[v3] == 0)
            A258995_best[v3] = (uint32_t)(m + 1);
    }
    if (A258995_best[n] == 0) return (seq_t)0;
    return (seq_t)(uint64_t)(A258995_best[n] - 1);
}
