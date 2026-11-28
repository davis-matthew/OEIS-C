/*
 * A364964  Numbers k such that k is a multiple of A243071(k).
 * https://oeis.org/A364964
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. If k = 2^e*m with m odd, then A243071(k) =
 *            2^e*A243071(m) (A243071(2^e) = 2^(e-1)), so the terms are 2^e
 *            (e>=1) and 2^e*m (e>=0) for odd m > 1 with m == 0 (mod
 *            A243071(m)). A243071(m) has pi(gpf(m)) + bigomega(m) - 1 bits,
 *            so a valid m <= B satisfies 2^(pi(gpf(m)) + bigomega(m) - 2) <=
 *            B....
 * Range:     u8 n <= 18, u16 n <= 56, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A364964_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

/* A064989 for odd m > 1 */
static uint64_t A364964_f(uint64_t m)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    size_t i;
    uint64_t res = 1;
    factor_u64(m, pr, ex, &cnt);
    for (i = 0; i < cnt; ++i) {
        uint64_t b, e;
        if (pr[i] == 2) continue;
        b = A364964_prev_prime(pr[i]);
        for (e = 0; e < ex[i]; ++e) res *= b;
    }
    return res;
}

/* A243071(n); caller guarantees the result fits (it is <= n here) */
static uint64_t A364964_go(uint64_t n)
{
    if (n == 1) return 0;
    if (n == 2) return 1;
    if ((n & 1ULL) == 0) {
        unsigned k = 0;
        unsigned j;
        uint64_t v;
        while ((n & 1ULL) == 0) { n >>= 1; ++k; }
        if (n == 1) { v = 1; k -= 1; }
        else v = A364964_go(n);
        for (j = 0; j < k; ++j) v = v * 2;
        return v;
    }
    return 1 + 2 * A364964_go(A364964_f(n));
}

static int A364964_lg(uint64_t x)
{
    int r = -1;
    while (x) { x >>= 1; ++r; }
    return r;
}

static uint64_t A364964_P[80];   /* odd primes: P[j] has pi = j + 2 */
static int A364964_np = 0;

static uint64_t *A364964_odd = NULL;
static size_t A364964_nodd = 0, A364964_capodd = 0;

static void A364964_push_odd(uint64_t m)
{
    if (A364964_nodd == A364964_capodd) {
        A364964_capodd = A364964_capodd ? 2 * A364964_capodd : 64;
        A364964_odd = (uint64_t *)realloc(A364964_odd, A364964_capodd * sizeof(uint64_t));
    }
    A364964_odd[A364964_nodd++] = m;
}

static void A364964_dfs(int i, uint64_t m, int om, uint64_t B, int lgB)
{
    int j;
    for (j = i; j < A364964_np; ++j) {
        uint64_t p = A364964_P[j];
        int r = j + 2;
        uint64_t nm;
        int bits;
        if (m > B / p) break;
        if (r + (om + 1) - 2 > lgB) break;
        nm = m * p;
        bits = r + (om + 1) - 1;                /* bit length of A243071(nm) */
        if (bits - 1 <= A364964_lg(nm)) {
            uint64_t v = A364964_go(nm);
            if (v != 0 && v <= nm && nm % v == 0) A364964_push_odd(nm);
        }
        A364964_dfs(j, nm, om + 1, B, lgB);
    }
}

static int A364964_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, w = *(const uint64_t *)y;
    return (u > w) - (u < w);
}

static uint64_t *A364964_terms = NULL;
static size_t A364964_nterms = 0;

seq_t a(idx_t n)
{
    uint64_t B;
    if (n < 1) return (seq_t)0;
    if ((size_t)n <= A364964_nterms) return (seq_t)A364964_terms[n - 1];
    if (A364964_np == 0) {
        uint64_t q = 3;
        while (A364964_np < 80) {
            if (is_prime((idx_t)q)) A364964_P[A364964_np++] = q;
            q += 2;
        }
    }
    B = (uint64_t)1 << 10;
    for (;;) {
        int lgB = A364964_lg(B);
        size_t i, cnt = 0, cap = 0;
        uint64_t *t = NULL;
        A364964_nodd = 0;
        A364964_dfs(0, 1, 0, B, lgB);
        for (i = 0; i < A364964_nodd; ++i) {
            uint64_t m = A364964_odd[i];
            for (;;) {
                if (cnt == cap) {
                    cap = cap ? 2 * cap : 256;
                    t = (uint64_t *)realloc(t, cap * sizeof(uint64_t));
                }
                t[cnt++] = m;
                if (m > B / 2) break;
                m *= 2;
            }
        }
        {
            uint64_t m = 2;
            for (;;) {
                if (cnt == cap) {
                    cap = cap ? 2 * cap : 256;
                    t = (uint64_t *)realloc(t, cap * sizeof(uint64_t));
                }
                t[cnt++] = m;
                if (m > B / 2) break;
                m *= 2;
            }
        }
        qsort(t, cnt, sizeof(uint64_t), A364964_cmp);
        free(A364964_terms);
        A364964_terms = t;
        A364964_nterms = cnt;
        if ((size_t)n <= cnt) return (seq_t)t[n - 1];
        if (B >= ((uint64_t)1 << 58)) return (seq_t)0;
        B <<= 4;
    }
}
