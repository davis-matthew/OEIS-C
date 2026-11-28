/*
 * A364497  Numbers k such that k divides A243071(k).
 * https://oeis.org/A364497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search. k=1 is a term; for k = 2^e*o with o odd > 1, k |
 *            A243071(k) iff o | A243071(o), since A243071(2^e*o) =
 *            2^e*A243071(o). For odd o = Product q_t^a_t (q_t has prime index
 *            i_t, increasing), A243071(o) = (2^(i_1-1)-1) + Sum_{t<w}
 *            2^(S_t+i_t-1)*(2^(i_{t+1}-i_t)-1) + 2^(S_w+i_w-2), with S_...
 * Range:     u8 n <= 11, u16 n <= 39, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A364497_MAXT 8192

static uint64_t A364497_terms[A364497_MAXT];
static size_t A364497_cnt = 0;
static uint64_t A364497_N = 0;

static uint64_t A364497_pow2(uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m, b = 2 % m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

static int A364497_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A364497_run(uint64_t N)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)N, sizeof(uint32_t));
    uint32_t *pr = (uint32_t *)malloc((size_t)(N / 2 + 16) * sizeof(uint32_t));
    size_t np = 0;
    uint64_t m;
    A364497_cnt = 0;
    if (!spf || !pr) {
        free(spf); free(pr);
        A364497_N = 0;
        return;
    }
    for (m = 2; m < N; ++m) {
        if (spf[m] == 0) {
            spf[m] = (uint32_t)m;
            pr[np++] = (uint32_t)m;
            if (m <= (N - 1) / m) {
                uint64_t j;
                for (j = m * m; j < N; j += m)
                    if (spf[j] == 0) spf[j] = (uint32_t)m;
            }
        }
    }
    /* k = 1 */
    A364497_terms[A364497_cnt++] = 1;
    for (m = 3; m < N; m += 2) {
        uint64_t qi[32], qa[32];
        int w = 0, t;
        uint64_t x = m, res, S = 0;
        while (x > 1) {
            uint64_t q = spf[x], e = 0;
            size_t lo = 0, hi = np;
            while (x % q == 0) { x /= q; ++e; }
            while (lo < hi) {
                size_t mid = (lo + hi) / 2;
                if (pr[mid] < q) lo = mid + 1; else hi = mid;
            }
            qi[w] = (uint64_t)lo + 1;
            qa[w] = e;
            ++w;
        }
        res = (A364497_pow2(qi[0] - 1, m) + m - 1) % m;
        for (t = 0; t < w; ++t) {
            S += qa[t];
            if (t < w - 1) {
                uint64_t L = qi[t + 1] - qi[t];
                uint64_t u = (A364497_pow2(L, m) + m - 1) % m;
                res = (res + A364497_pow2(S + qi[t] - 1, m) * u) % m;
            } else {
                res = (res + A364497_pow2(S + qi[t] - 2, m)) % m;
            }
        }
        if (res == 0) {
            uint64_t v = m;
            while (v < N && A364497_cnt < A364497_MAXT) {
                A364497_terms[A364497_cnt++] = v;
                v <<= 1;
            }
        }
    }
    qsort(A364497_terms, A364497_cnt, sizeof(uint64_t), A364497_cmp);
    A364497_N = N;
    free(spf); free(pr);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    for (;;) {
        if (A364497_N != 0 && (uint64_t)n <= (uint64_t)A364497_cnt)
            return (seq_t)A364497_terms[n - 1];
        {
            uint64_t N = (A364497_N == 0) ? ((uint64_t)1 << 16) : A364497_N * 2;
            if (N > ((uint64_t)1 << 27)) return (seq_t)0;
            A364497_run(N);
            if (A364497_N == 0) return (seq_t)0;
        }
    }
}
