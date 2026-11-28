/*
 * A326148  Odd numbers > 1, not powers of primes, for which A326147(n) is
 *          equal to abs(A326146(n)).
 * https://oeis.org/A326148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) is the n-th odd non-prime-power m with p =
 *            A020639(m), d = sigma(m)-m-p > 0, and d | (m-p). Write m =
 *            B*q^e, where q is the largest prime factor of m and B > 1. If e
 *            = 1, the condition is k*d = m-p for some k < p, which gives q =
 *            (k*(sigma(B)-p)+p)/(B-k*(sigma(B)-B)). If B is prime,...
 * Range:     u8 n <= 3, u16 n <= 16, u32 n <= 519, u64 n <= 519,
 *            u128 n <= 519, big any n
 * Validated: full, pass, 519 terms through n = 519 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A326148_res = 0;
static size_t A326148_cnt = 0, A326148_cap = 0;
static uint64_t A326148_N = 0;
static uint32_t *A326148_pr = 0;
static size_t A326148_np = 0;

static void A326148_push(uint64_t v) {
    if (A326148_cnt == A326148_cap) {
        size_t nc = A326148_cap ? 2 * A326148_cap : 1024;
        uint64_t *t = (uint64_t *)realloc(A326148_res, nc * sizeof(uint64_t));
        if (!t) return;
        A326148_res = t;
        A326148_cap = nc;
    }
    A326148_res[A326148_cnt++] = v;
}

static void A326148_process(uint64_t B, uint64_t sB, uint64_t p, uint64_t r, size_t i) {
    uint64_t N = A326148_N;
    /* largest prime q > r with exponent 1 */
    if (B == r) {
        uint64_t q = 2 * r - 1;
        if (q <= N / B && is_prime_u64(q)) A326148_push(B * q);
    } else {
        uint64_t s = sB - B;
        for (uint64_t k = 1; k < p && k * s < B; k++) {
            uint64_t num = k * (sB - p) + p;
            uint64_t den = B - k * s;
            if (num % den == 0) {
                uint64_t q = num / den;
                if (q > r && q <= N / B && is_prime_u64(q)) A326148_push(B * q);
            }
        }
    }
    /* largest prime q > r with exponent >= 2 */
    for (size_t t = i + 1; t < A326148_np; t++) {
        uint64_t q = A326148_pr[t];
        if (q > N / B / q) break;
        uint64_t qe = q, sq = 1 + q;
        while (qe <= N / B / q) {
            qe *= q;
            sq += qe;
            uint64_t m = B * qe;
            uint64_t sig = sB * sq;
            uint64_t d = sig - m - p;
            if (d != 0 && (m - p) % d == 0) A326148_push(m);
        }
    }
}

static void A326148_dfs(uint64_t A, uint64_t sA, size_t j, uint64_t p) {
    uint64_t N = A326148_N;
    for (size_t i = j; i < A326148_np; i++) {
        uint64_t r = A326148_pr[i];
        if (A > N / r / r) break;
        uint64_t pe = 1, sp = 1;
        for (;;) {
            if (pe > N / r / A) break;
            pe *= r;
            sp += pe;
            uint64_t B = A * pe;
            if (B > N / r) break;
            uint64_t sB = sA * sp;
            uint64_t pp = p ? p : r;
            A326148_process(B, sB, pp, r, i);
            A326148_dfs(B, sB, i + 1, pp);
        }
    }
}

static int A326148_cmp(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A326148_build(uint64_t N) {
    A326148_N = N;
    A326148_cnt = 0;
    uint64_t L = 1;
    while ((L + 1) * (L + 1) <= N) L++;
    L += 2;
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    free(A326148_pr);
    A326148_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)L / 2 + 2));
    A326148_np = 0;
    for (uint64_t i = 3; i <= L; i += 2) {
        if (!comp[i]) {
            A326148_pr[A326148_np++] = (uint32_t)i;
            for (uint64_t j2 = i * i; j2 <= L; j2 += 2 * i) comp[j2] = 1;
        }
    }
    free(comp);
    A326148_dfs(1, 1, 0, 0);
    qsort(A326148_res, A326148_cnt, sizeof(uint64_t), A326148_cmp);
}

seq_t a(idx_t n) {
    if (A326148_N == 0) A326148_build((uint64_t)1 << 20);
    while ((uint64_t)A326148_cnt < (uint64_t)n && A326148_N < ((uint64_t)1 << 42))
        A326148_build(A326148_N * 4);
    if (n < 1 || (uint64_t)n > (uint64_t)A326148_cnt) return (seq_t)0;
    return (seq_t)A326148_res[n - 1];
}
