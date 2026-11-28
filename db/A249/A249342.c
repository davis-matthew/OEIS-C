/*
 * A249342  Position of the first occurrence of n-th noncomposite number,
 *          A008578(n), in A249337; positions of records in A249072.
 * https://oeis.org/A249342
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A249337(k) = A008578(n) (1, then the
 *            (n-1)-th prime); found by simulating A249337 with a sieve
 * Range:     u8 n <= 14, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A249342_S = NULL;
static uint64_t *A249342_cnt = NULL;
static uint64_t A249342_lim = 0;
static uint64_t *A249342_T = NULL;
static uint64_t *A249342_SS = NULL;
static size_t A249342_len = 0, A249342_cap = 0;

static void A249342_ensure(uint64_t need)
{
    if (need <= A249342_lim) return;
    uint64_t L = need * 2 + 16;
    uint64_t *S = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint64_t *spf = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint64_t *cnt = (uint64_t *)calloc((size_t)L + 1, sizeof(uint64_t));
    uint64_t idx = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            ++idx;
            S[i] = idx;
            spf[i] = i;
            if (i * i <= L)
                for (uint64_t j = i * i; j <= L; j += i)
                    if (spf[j] == 0) spf[j] = i;
        } else {
            uint64_t p = spf[i];
            S[i] = S[i / p] + S[p];
        }
    }
    for (size_t k = 0; k < A249342_len; ++k) cnt[A249342_SS[k]]++;
    free(spf);
    free(A249342_S);
    free(A249342_cnt);
    A249342_S = S;
    A249342_cnt = cnt;
    A249342_lim = L;
}

static void A249342_push(uint64_t t)
{
    if (A249342_len == A249342_cap) {
        A249342_cap = A249342_cap ? A249342_cap * 2 : 64;
        A249342_T = (uint64_t *)realloc(A249342_T, A249342_cap * sizeof(uint64_t));
        A249342_SS = (uint64_t *)realloc(A249342_SS, A249342_cap * sizeof(uint64_t));
    }
    A249342_ensure(t + A249342_len + 2);
    uint64_t s = A249342_S[t];
    A249342_T[A249342_len] = t;
    A249342_SS[A249342_len] = s;
    ++A249342_len;
    A249342_cnt[s]++;
}

static uint64_t A249342_target(uint64_t n)
{
    if (n == 1) return 1;
    uint64_t cnt = 0, x = 1;
    while (cnt < n - 1) {
        ++x;
        bool isp = true;
        for (uint64_t d = 2; d * d <= x; ++d)
            if (x % d == 0) { isp = false; break; }
        if (isp) ++cnt;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (A249342_len == 0) {
        A249342_push(1);
        A249342_push(2);
    }
    uint64_t v = A249342_target((uint64_t)n);
    size_t i = 0;
    for (;;) {
        while (i < A249342_len) {
            if (A249342_T[i] == v) return (seq_t)(i + 1);
            ++i;
        }
        uint64_t t = A249342_cnt[A249342_SS[A249342_len - 1]];
        A249342_push(t);
    }
}
