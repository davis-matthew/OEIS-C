/*
 * A047706  Second differences of A047699.
 * https://oeis.org/A047706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A047699(n+2) - 2*A047699(n+1) + A047699(n); A047699 built
 *            by search with an exclusion bitset (A(0)=0, A(k+1)=A(k)+mex of
 *            all A(i)+-A(j))
 * Range:     u8 n <= 10, u16 n <= 161, u32 n <= 999, u64 n <= 999,
 *            u128 n <= 999, big any n
 * Validated: full, pass, 1000 terms through n = 999 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A047706_seq = NULL;
static size_t A047706_len = 0;
static size_t A047706_cap = 0;
static uint64_t *A047706_bits = NULL;
static size_t A047706_bitcap = 0; /* in bits */
static size_t A047706_mex = 0;

static void A047706_ensure_bits(size_t v)
{
    if (v >= A047706_bitcap) {
        size_t oldw = A047706_bitcap / 64;
        size_t need = v / 64 + 1;
        size_t neww = oldw ? oldw : 16;
        while (neww < need) neww *= 2;
        uint64_t *nb = (uint64_t *)realloc(A047706_bits, neww * sizeof(uint64_t));
        if (!nb) abort();
        A047706_bits = nb;
        for (size_t i = oldw; i < neww; i++) A047706_bits[i] = 0;
        A047706_bitcap = neww * 64;
    }
}

static void A047706_set(seq_t v)
{
    size_t i = (size_t)(long long)v;
    A047706_ensure_bits(i);
    A047706_bits[i >> 6] |= ((uint64_t)1 << (i & 63));
}

static bool A047706_test(size_t i)
{
    if (i >= A047706_bitcap) return false;
    return ((A047706_bits[i >> 6] >> (i & 63)) & 1u) != 0;
}

static void A047706_push(seq_t v)
{
    if (A047706_len + 1 > A047706_cap) {
        size_t nc = A047706_cap ? A047706_cap * 2 : 16;
        seq_t *nb = mem_resize(seq_t, A047706_seq, nc);
        if (!nb) abort();
        A047706_seq = nb;
        A047706_cap = nc;
    }
    A047706_seq[A047706_len++] = v;
}

static void A047706_build(size_t upto)
{
    if (A047706_len == 0) {
        A047706_push((seq_t)0);
        A047706_set((seq_t)0);
    }
    while (A047706_len <= upto) {
        while (A047706_test(A047706_mex)) A047706_mex++;
        seq_t v = A047706_seq[A047706_len - 1] + (seq_t)A047706_mex;
        size_t cnt = A047706_len;
        A047706_push(v);
        for (size_t i = 0; i < cnt; i++) {
            seq_t ai = A047706_seq[i];
            A047706_set(v + ai);
            A047706_set(v >= ai ? v - ai : ai - v);
        }
        A047706_set(v + v);
    }
}

seq_t a(idx_t n)
{
    A047706_build((size_t)n + 2);
    seq_t x0 = A047706_seq[n];
    seq_t x1 = A047706_seq[n + 1];
    seq_t x2 = A047706_seq[n + 2];
    return (x2 - x1) - (x1 - x0);
}
