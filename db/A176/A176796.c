/*
 * A176796  Numbers k such that A129307(k) + A129307(k+1) is a square.
 * https://oeis.org/A176796
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A129307(k)+A129307(k+1) is a square;
 *            search over A129307(k)=T(m_k), m_k = k-th m with 2m(m+1)+1 prime
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   is_prime_u64, is_square
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/is_square.h"

static uint64_t *A176796_ms = NULL;
static size_t A176796_ms_len = 0, A176796_ms_cap = 0;
static uint64_t A176796_next_m = 1;

static uint64_t *A176796_res = NULL;
static size_t A176796_res_len = 0, A176796_res_cap = 0;
static uint64_t A176796_next_k = 1;

static void A176796_need_m(size_t count)
{
    while (A176796_ms_len < count) {
        uint64_t m = A176796_next_m++;
        if (is_prime_u64(2 * m * (m + 1) + 1)) {
            if (A176796_ms_len == A176796_ms_cap) {
                A176796_ms_cap = A176796_ms_cap ? A176796_ms_cap * 2 : 64;
                A176796_ms = (uint64_t *)realloc(A176796_ms, A176796_ms_cap * sizeof(uint64_t));
                if (!A176796_ms) abort();
            }
            A176796_ms[A176796_ms_len++] = m;
        }
    }
}

static seq_t A176796_tri(uint64_t m)
{
    return ((seq_t)m * ((seq_t)m + 1)) / 2;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A176796_res_len < (size_t)n) {
        uint64_t k = A176796_next_k++;
        A176796_need_m((size_t)k + 1);
        seq_t s = A176796_tri(A176796_ms[k - 1]) + A176796_tri(A176796_ms[k]);
        if (is_square(s)) {
            if (A176796_res_len == A176796_res_cap) {
                A176796_res_cap = A176796_res_cap ? A176796_res_cap * 2 : 64;
                A176796_res = (uint64_t *)realloc(A176796_res, A176796_res_cap * sizeof(uint64_t));
                if (!A176796_res) abort();
            }
            A176796_res[A176796_res_len++] = k;
        }
    }
    return (seq_t)A176796_res[n - 1];
}
