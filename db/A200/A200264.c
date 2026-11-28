/*
 * A200264  Partial sums of A200263.
 * https://oeis.org/A200264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k=1..n} [digit sum of prime(k) is odd]; computed by
 *            incremental trial-division prime generation with cached prefix
 *            sums
 * Range:     u8 n <= 482, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>

static uint32_t *A200264_pr = NULL;
static uint32_t *A200264_ps = NULL;
static size_t A200264_sz = 0;
static size_t A200264_cap = 0;
static uint32_t A200264_cand = 2;

static unsigned A200264_dsum(uint32_t p)
{
    unsigned s = 0;
    while (p) { s += p % 10; p /= 10; }
    return s;
}

static void A200264_extend(size_t k)
{
    while (A200264_sz < k) {
        uint32_t p = A200264_cand;
        bool ok = true;
        for (size_t i = 0; i < A200264_sz; ++i) {
            uint32_t q = A200264_pr[i];
            if ((uint64_t)q * q > p) break;
            if (p % q == 0) { ok = false; break; }
        }
        A200264_cand = (p == 2) ? 3 : p + 2;
        if (!ok) continue;
        if (A200264_sz == A200264_cap) {
            A200264_cap = A200264_cap ? A200264_cap * 2 : 64;
            A200264_pr = (uint32_t *)realloc(A200264_pr, A200264_cap * sizeof(uint32_t));
            A200264_ps = (uint32_t *)realloc(A200264_ps, A200264_cap * sizeof(uint32_t));
            if (!A200264_pr || !A200264_ps) abort();
        }
        uint32_t prev = A200264_sz ? A200264_ps[A200264_sz - 1] : 0;
        A200264_pr[A200264_sz] = p;
        A200264_ps[A200264_sz] = prev + (A200264_dsum(p) & 1u);
        A200264_sz++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A200264_extend((size_t)n);
    return (seq_t)A200264_ps[(size_t)n - 1];
}
