/*
 * A180493  Numbers n such that prime(n)! is divisible by A180491(prime(n)).
 * https://oeis.org/A180493
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  hard, more, nonn
 * Formula:   a(n) = n-th number m such that prime(m)! is divisible by
 *            prod_{k=2}^{prime(m)-1} (prime(m) mod k); found by search with
 *            prime-exponent comparison (Legendre)
 * Range:     u8 n <= 33, u16 n <= 33, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t *A180493_spf = NULL;
static uint32_t *A180493_pr = NULL;
static size_t A180493_np = 0;
static uint32_t A180493_L = 0;
static uint32_t *A180493_cnt = NULL;
static uint64_t *A180493_terms = NULL;
static size_t A180493_nt = 0, A180493_cap = 0;
static uint64_t A180493_next = 1;

static void A180493_grow(uint32_t L)
{
    free(A180493_spf); free(A180493_pr); free(A180493_cnt);
    A180493_spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    A180493_pr = (uint32_t *)malloc(((size_t)L / 2 + 16) * sizeof(uint32_t));
    A180493_cnt = (uint32_t *)malloc(((size_t)L + 1) * sizeof(uint32_t));
    if (!A180493_spf || !A180493_pr || !A180493_cnt) abort();
    A180493_np = 0;
    for (uint32_t i = 2; i <= L; ++i) {
        if (A180493_spf[i] == 0) {
            A180493_spf[i] = i;
            A180493_pr[A180493_np++] = i;
            if ((uint64_t)i * i <= L)
                for (uint32_t j = i * i; j <= L; j += i)
                    if (A180493_spf[j] == 0) A180493_spf[j] = i;
        }
    }
    A180493_L = L;
}

static bool A180493_test(uint64_t m)
{
    while (A180493_np < m) {
        uint32_t L = A180493_L ? A180493_L * 2 : (1u << 16);
        A180493_grow(L);
    }
    uint32_t p = A180493_pr[m - 1];
    for (uint32_t i = 0; i <= p; ++i) A180493_cnt[i] = 0;
    for (uint32_t k = 2; k < p; ++k) {
        uint32_t r = p % k;
        while (r > 1) {
            uint32_t q = A180493_spf[r];
            A180493_cnt[q]++;
            r /= q;
        }
    }
    for (size_t i = 0; i < A180493_np && A180493_pr[i] <= p; ++i) {
        uint32_t q = A180493_pr[i];
        if (A180493_cnt[q] == 0) continue;
        uint64_t leg = 0, t = p / q;
        while (t) { leg += t; t /= q; }
        if (A180493_cnt[q] > leg) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    while (A180493_nt < (size_t)n) {
        uint64_t m = A180493_next++;
        if (A180493_test(m)) {
            if (A180493_nt == A180493_cap) {
                A180493_cap = A180493_cap ? A180493_cap * 2 : 1024;
                A180493_terms = (uint64_t *)realloc(A180493_terms, A180493_cap * sizeof(uint64_t));
                if (!A180493_terms) abort();
            }
            A180493_terms[A180493_nt++] = m;
        }
    }
    return (seq_t)A180493_terms[(size_t)n - 1];
}
