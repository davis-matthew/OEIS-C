/*
 * A107822  Indices of primes occurring in A107802.
 * https://oeis.org/A107822
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = pi(A107802(n)); A107802: a(1)=3, a(n) = smallest unused
 *            prime sharing a digit with a(n-1). Computed by sieve + greedy
 *            search
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const uint32_t A107822_LIMIT = 5000000;
static uint64_t *A107822_primes = NULL;
static uint16_t *A107822_mask = NULL;
static bool *A107822_used = NULL;
static int *A107822_dl[10];
static size_t A107822_dc[10];
static size_t A107822_dp[10];
static size_t A107822_cnt = 0;
static seq_t *A107822_seq = NULL;
static size_t A107822_len = 0, A107822_cap = 0;
static uint16_t A107822_last = 0;
static bool A107822_init_done = false;

static uint16_t A107822_dmask(uint64_t x) {
    uint16_t m = 0;
    if (x == 0) return 1;
    while (x) {
        m |= (uint16_t)(1u << (unsigned)(x % 10));
        x /= 10;
    }
    return m;
}

static void A107822_init(void) {
    if (A107822_init_done) return;
    A107822_init_done = true;
    char *isp = (char *)malloc(A107822_LIMIT + 1);
    for (uint32_t i = 0; i <= A107822_LIMIT; ++i) isp[i] = 1;
    isp[0] = isp[1] = 0;
    for (uint32_t i = 2; (uint64_t)i * i <= A107822_LIMIT; ++i)
        if (isp[i])
            for (uint64_t j = (uint64_t)i * i; j <= A107822_LIMIT; j += i)
                isp[(size_t)j] = 0;
    size_t est = A107822_LIMIT / 10;
    A107822_primes = (uint64_t *)malloc(est * sizeof(uint64_t));
    A107822_mask = (uint16_t *)malloc(est * sizeof(uint16_t));
    for (int d = 0; d < 10; ++d) {
        A107822_dl[d] = (int *)malloc(est * sizeof(int));
        A107822_dc[d] = 0;
        A107822_dp[d] = 0;
    }
    for (uint32_t i = 2; i <= A107822_LIMIT; ++i) {
        if (!isp[i]) continue;
        if (A107822_cnt == est) {
            est *= 2;
            A107822_primes = (uint64_t *)realloc(A107822_primes, est * sizeof(uint64_t));
            A107822_mask = (uint16_t *)realloc(A107822_mask, est * sizeof(uint16_t));
            for (int d = 0; d < 10; ++d)
                A107822_dl[d] = (int *)realloc(A107822_dl[d], est * sizeof(int));
        }
        A107822_primes[A107822_cnt] = i;
        uint16_t m = A107822_dmask(i);
        A107822_mask[A107822_cnt] = m;
        for (int d = 0; d < 10; ++d)
            if (m & (1u << d)) A107822_dl[d][A107822_dc[d]++] = (int)A107822_cnt;
        ++A107822_cnt;
    }
    free(isp);
    A107822_used = (bool *)calloc(A107822_cnt, sizeof(bool));
    A107822_cap = 256;
    A107822_seq = mem_new(seq_t, A107822_cap);
    A107822_len = 0;
    A107822_seq[A107822_len++] = (seq_t)2; /* pi(3) */
    A107822_used[1] = true;
    A107822_last = A107822_mask[1];
}

static void A107822_prepare(idx_t n) {
    if (n == 0) return;
    A107822_init();
    while (A107822_len < (size_t)n) {
        int best_idx = -1;
        uint64_t best_p = 0;
        for (int d = 0; d < 10; ++d) {
            if (!(A107822_last & (1u << d))) continue;
            while (A107822_dp[d] < A107822_dc[d] &&
                   A107822_used[A107822_dl[d][A107822_dp[d]]])
                ++A107822_dp[d];
            if (A107822_dp[d] == A107822_dc[d]) continue;
            int ci = A107822_dl[d][A107822_dp[d]];
            uint64_t cand = A107822_primes[ci];
            if (best_idx == -1 || cand < best_p) {
                best_idx = ci;
                best_p = cand;
            }
        }
        if (best_idx < 0) return;
        A107822_used[best_idx] = true;
        if (A107822_cap <= A107822_len + 1) {
            A107822_cap *= 2;
            A107822_seq = mem_resize(seq_t, A107822_seq, A107822_cap);
        }
        A107822_seq[A107822_len++] = (seq_t)((uint64_t)best_idx + 1);
        A107822_last = A107822_mask[best_idx];
    }
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    A107822_prepare(n);
    if ((size_t)n > A107822_len) return 0;
    return A107822_seq[n - 1];
}
