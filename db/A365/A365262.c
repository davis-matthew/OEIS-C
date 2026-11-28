/*
 * A365262  Numbers k which never require the maximum number of steps for the
 *          Euclidean algorithm to compute gcd(k,m) for any m > k.
 * https://oeis.org/A365262
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. k is a term iff for every m with k < m <= 64*k,
 *            steps(m,k) < A034883(m), where steps(m,k) is the number of
 *            Euclidean division steps for gcd(m,k) and A034883(m) =
 *            max_{0<=i<m} steps(m,i). steps(m,k) = 1 + steps(k, m mod k) is
 *            tabulated per residue; A034883(m) is computed exactly (cached)
 *            o...
 * Range:     u8 n <= 9, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

static uint64_t *A365262_terms = 0;
static size_t A365262_cnt = 0, A365262_cap = 0;
static uint64_t A365262_next = 1;

static uint8_t *A365262_lb = 0;   /* lower bound (or exact) of A034883(m) */
static uint8_t *A365262_ex = 0;   /* 1 if lb[m] is exact */
static uint64_t A365262_lim = 0;  /* arrays valid for m <= lim */

static unsigned A365262_steps(uint64_t x, uint64_t y)
{
    unsigned s = 0;
    while (y != 0) {
        uint64_t r = x % y;
        x = y;
        y = r;
        ++s;
    }
    return s;
}

static void A365262_ensure(uint64_t M)
{
    if (M <= A365262_lim) return;
    uint64_t nl = A365262_lim ? A365262_lim : 1024;
    while (nl < M) nl *= 2;
    A365262_lb = (uint8_t *)realloc(A365262_lb, (size_t)(nl + 1));
    A365262_ex = (uint8_t *)realloc(A365262_ex, (size_t)(nl + 1));
    uint64_t start = A365262_lim ? A365262_lim + 1 : 0;
    for (uint64_t m = start; m <= nl; ++m) {
        unsigned best = 0;
        uint64_t i0 = (m * 618034ULL) / 1000000ULL;
        for (int d = -8; d <= 8; ++d) {
            long long ii = (long long)i0 + d;
            if (ii <= 0 || (uint64_t)ii >= m) continue;
            unsigned s = A365262_steps(m, (uint64_t)ii);
            if (s > best) best = s;
        }
        A365262_lb[m] = (uint8_t)best;
        A365262_ex[m] = 0;
    }
    A365262_lim = nl;
}

static unsigned A365262_exact(uint64_t m)
{
    if (A365262_ex[m]) return A365262_lb[m];
    unsigned best = 0;
    for (uint64_t i = 1; i < m; ++i) {
        unsigned s = A365262_steps(m, i);
        if (s > best) best = s;
    }
    A365262_lb[m] = (uint8_t)best;
    A365262_ex[m] = 1;
    return best;
}

static bool A365262_isterm(uint64_t k)
{
    uint64_t M = 64 * k;
    A365262_ensure(M);
    uint8_t *S = (uint8_t *)malloc((size_t)k);
    for (uint64_t r = 0; r < k; ++r)
        S[r] = (uint8_t)(1 + A365262_steps(k, r));
    bool ok = true;
    uint64_t r = 1 % k;
    for (uint64_t m = k + 1; m <= M; ++m) {
        unsigned s = S[r];
        if (++r == k) r = 0;
        if (s < A365262_lb[m]) continue;
        if (A365262_exact(m) == s) { ok = false; break; }
    }
    free(S);
    return ok;
}

seq_t a(idx_t n)
{
    while (A365262_cnt < (size_t)n) {
        if (A365262_isterm(A365262_next)) {
            if (A365262_cnt == A365262_cap) {
                A365262_cap = A365262_cap ? A365262_cap * 2 : 128;
                A365262_terms = (uint64_t *)realloc(A365262_terms, A365262_cap * sizeof(uint64_t));
            }
            A365262_terms[A365262_cnt++] = A365262_next;
        }
        ++A365262_next;
    }
    return (seq_t)A365262_terms[n - 1];
}
