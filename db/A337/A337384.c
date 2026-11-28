/*
 * A337384  Numbers k for which A003973(k) is equal to 2*sigma(k).
 * https://oeis.org/A337384
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search for all k <= N (N grows 4x until enough terms) by DFS
 *            over prime factorizations k = m*P, keeping R(m) =
 *            A003973(m)/sigma(m) < 2; the final prime P (exponent 1) is
 *            solved from (nextprime(P)+1)/(P+1) = 2/R(m), i.e. P+1 =
 *            g*A/(2B-A) for prime gap g, where R(m) = A/B
 * Range:     u8 n <= 4, u16 n <= 25, u32 n <= 600, u64 n <= 600,
 *            u128 n <= 600, big any n
 * Validated: full, pass, 600 terms through n = 600 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A337384_T = 0;
static size_t A337384_Tc = 0, A337384_Tcap = 0;
static uint64_t A337384_N = 0;
static uint64_t *A337384_pr = 0;
static size_t A337384_prc = 0;

#define A337384_GMAX 1550u

static void A337384_push(uint64_t k) {
    if (A337384_Tc == A337384_Tcap) {
        A337384_Tcap = A337384_Tcap ? A337384_Tcap * 2 : 256;
        A337384_T = (uint64_t *)realloc(A337384_T, A337384_Tcap * sizeof(uint64_t));
    }
    A337384_T[A337384_Tc++] = k;
}

static uint64_t A337384_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static unsigned A337384_bitlen(uint64_t x) {
    unsigned L = 0;
    while (x) { L++; x >>= 1; }
    return L;
}

static int A337384_cmp(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A337384_sieve(uint64_t lim) {
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    size_t cnt = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (!comp[i]) {
            cnt++;
            for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    free(A337384_pr);
    A337384_pr = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    A337384_prc = 0;
    for (uint64_t i = 2; i <= lim; i++)
        if (!comp[i]) A337384_pr[A337384_prc++] = i;
    free(comp);
}

/* find primes P > plast, P <= rest, with A*(Q+1) == 2*B*(P+1), Q = nextprime(P) */
static void A337384_finish(uint64_t m, uint64_t rest, uint64_t plast,
                           uint64_t A, uint64_t B) {
    uint64_t D = 2 * B - A;
    uint64_t G = A337384_gcd(A, D);
    uint64_t Dp = D / G;
    uint64_t step = (Dp % 2 == 0) ? Dp : 2 * Dp;
    if (step > A337384_GMAX) return;
    unsigned L = A337384_bitlen(rest);
    uint64_t gcap = (uint64_t)L * L;
    if (gcap > A337384_GMAX) gcap = A337384_GMAX;
    unsigned __int128 lo = ((unsigned __int128)(plast + 2) * D + A - 1) / A;
    unsigned __int128 hi = ((unsigned __int128)rest + 1) * D / A;
    if (hi > gcap) hi = gcap;
    if (lo > hi) return;
    uint64_t g = (((uint64_t)lo + step - 1) / step) * step;
    if (g == 0) g = step;
    for (; g <= (uint64_t)hi; g += step) {
        unsigned __int128 num = (unsigned __int128)g * A;
        if (num % D != 0) continue;
        unsigned __int128 P1 = num / D;
        if (P1 < 2) continue;
        uint64_t P = (uint64_t)(P1 - 1);
        if (P <= plast || P > rest) continue;
        if (!is_prime_u64(P)) continue;
        uint64_t Q = P + g;
        if (!is_prime_u64(Q)) continue;
        bool ok = true;
        for (uint64_t t = P + 2; t < Q; t += 2)
            if (is_prime_u64(t)) { ok = false; break; }
        if (ok) A337384_push(m * P);
    }
}

static void A337384_dfs(uint64_t m, size_t start, uint64_t plast,
                        uint64_t A, uint64_t B) {
    uint64_t rest = A337384_N / m;
    A337384_finish(m, rest, plast, A, B);
    for (size_t i = start; i + 1 < A337384_prc; i++) {
        uint64_t p = A337384_pr[i];
        if (p > rest / p) break;
        uint64_t q = A337384_pr[i + 1];
        unsigned __int128 A1 = (unsigned __int128)A * (1 + q);
        unsigned __int128 B1 = (unsigned __int128)B * (1 + p);
        if (A1 >= 2 * B1) continue;
        if (q <= rest / p)
            A337384_dfs(m * p, i + 1, p, (uint64_t)A1, (uint64_t)B1);
        uint64_t pe = p;
        unsigned __int128 sp = 1 + p, qe = q, sq = 1 + q;
        while (pe <= rest / p) {
            pe *= p;
            sp += pe;
            qe *= q;
            sq += qe;
            unsigned __int128 A2 = (unsigned __int128)A * sq;
            unsigned __int128 B2 = (unsigned __int128)B * sp;
            if (A2 > 2 * B2) break;
            if (A2 == 2 * B2) { A337384_push(m * pe); break; }
            A337384_dfs(m * pe, i + 1, p, (uint64_t)A2, (uint64_t)B2);
        }
    }
}

seq_t a(idx_t n) {
    while (A337384_Tc < (size_t)n) {
        A337384_N = A337384_N ? A337384_N * 4 : ((uint64_t)1 << 16);
        A337384_Tc = 0;
        uint64_t s = 1;
        while ((s + 1) * (s + 1) <= A337384_N) s++;
        A337384_sieve(s + 2000);
        A337384_dfs(1, 0, 1, 1, 1);
        if (A337384_Tc)
            qsort(A337384_T, A337384_Tc, sizeof(uint64_t), A337384_cmp);
    }
    return (seq_t)A337384_T[n - 1];
}
