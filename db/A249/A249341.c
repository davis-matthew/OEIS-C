/*
 * A249341  Positions of ones in A249337; positions of zeros in A249072.
 * https://oeis.org/A249341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A249337, i.e. the n-th k with
 *            A056239(A249337(k)) = 0; computed by direct simulation of
 *            A249337 with a sieve of A056239
 * Range:     u8 n <= 14, u16 n <= 395, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A249341_S = NULL;
static uint32_t *A249341_cnt = NULL;
static uint64_t A249341_lim = 0;
static uint64_t *A249341_pos = NULL;
static size_t A249341_np = 0, A249341_cap = 0;
static uint64_t A249341_m = 0;
static uint32_t A249341_prev = 0;

static void A249341_ensure(uint64_t need)
{
    if (need <= A249341_lim) return;
    uint64_t L = need * 2 + 16;
    uint32_t *S = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *cnt = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t idx = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            ++idx;
            S[i] = idx;
            spf[i] = (uint32_t)i;
            if (i * i <= L)
                for (uint64_t j = i * i; j <= L; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        } else {
            uint32_t p = spf[i];
            S[i] = S[i / p] + S[p];
        }
    }
    for (uint64_t i = 0; i <= A249341_lim && A249341_cnt; ++i) cnt[i] = A249341_cnt[i];
    free(spf);
    free(A249341_S);
    free(A249341_cnt);
    A249341_S = S;
    A249341_cnt = cnt;
    A249341_lim = L;
}

static void A249341_addpos(uint64_t p)
{
    if (A249341_np == A249341_cap) {
        A249341_cap = A249341_cap ? A249341_cap * 2 : 64;
        A249341_pos = (uint64_t *)realloc(A249341_pos, A249341_cap * sizeof(uint64_t));
    }
    A249341_pos[A249341_np++] = p;
}

seq_t a(idx_t n)
{
    if (A249341_m == 0) {
        A249341_ensure(16);
        A249341_cnt[A249341_S[1]]++;   /* a(1)=1, sum 0 */
        A249341_cnt[A249341_S[2]]++;   /* a(2)=2, sum 1 */
        A249341_prev = A249341_S[2];
        A249341_m = 2;
        A249341_addpos(1);
    }
    while (A249341_np < (size_t)n) {
        uint32_t t = A249341_cnt[A249341_prev];
        A249341_ensure((uint64_t)t);
        uint32_t s = A249341_S[t];
        A249341_cnt[s]++;
        A249341_prev = s;
        ++A249341_m;
        if (t == 1) A249341_addpos(A249341_m);
    }
    return (seq_t)A249341_pos[(size_t)n - 1];
}
