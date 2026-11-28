/*
 * A348629  Nonexponential highly abundant numbers: numbers m such that
 *          nesigma(m) > nesigma(k) for all k < m, where nesigma(k) is the sum
 *          of nonexponential divisors of n (A160135).
 * https://oeis.org/A348629
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. a(n) is the n-th m with nesigma(m) >
 *            nesigma(k) for all k < m, where nesigma(m) = sigma(m) -
 *            esigma(m), nesigma(1) = 1 (A160135). Each next record is found
 *            by a depth-first search over prime factorizations, pruned with
 *            an upper bound on the abundancy
 * Range:     u8 n <= 20, u16 n <= 94, u32 n <= 464, u64 n <= 577,
 *            u128 n <= 577, big any n
 * Validated: full, pass, 577 terms through n = 577 (2026-11-26)
 * Helpers:   is_prime_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/isqrt_u64.h"
#include "../utils/is_prime_u64.h"

static uint64_t *A348629_rec = NULL;
static uint64_t *A348629_recf = NULL;
static size_t A348629_cnt = 0, A348629_cap = 0;

static uint32_t *A348629_pr = NULL;
static size_t A348629_np = 0;
static uint64_t A348629_plim = 0;

static uint64_t A348629_lo, A348629_hi, A348629_R, A348629_best, A348629_bestf;

static void A348629_ensure_primes(uint64_t need)
{
    if (need <= A348629_plim) return;
    uint64_t lim = need * 2 + 1000;
    char *s = (char *)calloc((size_t)lim + 1, 1);
    free(A348629_pr);
    A348629_pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)lim / 2 + 16));
    A348629_np = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (!s[i]) {
            A348629_pr[A348629_np++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= lim; j += i) s[j] = 1;
        }
    }
    free(s);
    A348629_plim = lim;
}

/* upper bound on sigma(r)/r for r <= Y with all prime factors >= pr[j] */
static long double A348629_bnd(size_t j, long double Y)
{
    long double prod = 1.0L, B = 1.0L;
    for (; j < A348629_np; j++) {
        long double p = (long double)A348629_pr[j];
        if (prod * p > Y) return B;
        prod *= p;
        B *= p / (p - 1.0L);
    }
    return 1e30L;
}

static void A348629_dfs(uint64_t P, uint64_t sg, uint64_t es, size_t idx, uint64_t pl)
{
    if (P > A348629_lo && P <= A348629_hi && sg - es > A348629_R) {
        A348629_best = P;
        A348629_bestf = sg - es;
        A348629_hi = P - 1;
        return;
    }
    if (P > A348629_hi) return;
    bool broke = false;
    for (size_t j = idx; j < A348629_np; j++) {
        uint64_t q = A348629_pr[j];
        if ((unsigned __int128)P * q * q > A348629_hi) break;
        long double Y = (long double)A348629_hi / (long double)P;
        long double lhs = ((long double)sg * A348629_bnd(j, Y) - (long double)es) * Y;
        if (lhs * (1.0L + 1e-9L) < (long double)A348629_R) { broke = true; break; }
        uint64_t pe = q, sf = 1 + q;
        unsigned e = 1;
        while ((unsigned __int128)P * pe <= A348629_hi) {
            /* exponential-divisor factor: sum_{d|e} q^d */
            uint64_t ef = 0, pw = 1;
            for (unsigned d = 1; d <= e; d++) {
                pw *= q;
                if (e % d == 0) ef += pw;
            }
            A348629_dfs(P * pe, sg * sf, es * ef, j + 1, q);
            if (pe > A348629_hi / q) break;
            pe *= q;
            sf += pe;
            e++;
        }
    }
    if (broke) return;
    if (P > A348629_hi) return;
    /* tail: a single prime q with P*q^2 > hi, exponent 1 */
    uint64_t lim = A348629_hi / P;
    uint64_t qs = isqrt_u64(lim) + 1;
    if (qs < pl + 1) qs = pl + 1;
    uint64_t t = A348629_lo / P + 1;
    if (qs < t) qs = t;
    uint64_t d = sg - es;
    if (d == 0) {
        if (sg <= A348629_R) return;
    } else if (A348629_R >= sg) {
        uint64_t th = (A348629_R - sg) / d + 1;
        if (qs < th) qs = th;
    }
    for (uint64_t q = qs; q <= lim; q++) {
        if (is_prime_u64(q)) {
            A348629_best = P * q;
            A348629_bestf = q * d + sg;
            A348629_hi = A348629_best - 1;
            return;
        }
    }
}

static void A348629_push(uint64_t m, uint64_t f)
{
    if (A348629_cnt == A348629_cap) {
        A348629_cap = A348629_cap ? A348629_cap * 2 : 1024;
        A348629_rec = (uint64_t *)realloc(A348629_rec, sizeof(uint64_t) * A348629_cap);
        A348629_recf = (uint64_t *)realloc(A348629_recf, sizeof(uint64_t) * A348629_cap);
    }
    A348629_rec[A348629_cnt] = m;
    A348629_recf[A348629_cnt] = f;
    A348629_cnt++;
}

static void A348629_next_term(void)
{
    uint64_t lo = A348629_rec[A348629_cnt - 1];
    uint64_t R = A348629_recf[A348629_cnt - 1];
    for (;;) {
        uint64_t hi = lo + lo / 8 + 16;
        A348629_ensure_primes(isqrt_u64(hi) + 2);
        A348629_lo = lo; A348629_hi = hi; A348629_R = R;
        A348629_best = 0; A348629_bestf = 0;
        A348629_dfs(1, 1, 1, 0, 1);
        if (A348629_best) {
            A348629_push(A348629_best, A348629_bestf);
            return;
        }
        lo = hi;
    }
}

seq_t a(idx_t n)
{
    if (A348629_cnt == 0) A348629_push(1, 1);   /* nesigma(1) = 1 */
    while (A348629_cnt < (size_t)n) A348629_next_term();
    return (seq_t)A348629_rec[(size_t)n - 1];
}
