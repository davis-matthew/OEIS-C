/*
 * A305297  Restricted growth sequence transform of A292260, formed from
 *          0-digits in ternary representation of A245612(n).
 * https://oeis.org/A305297
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of A292260(n), where A292260(n) = sum of
 *            2^i over the 0-digits (position i from the right) in the ternary
 *            expansion of A245612(n); a(0)=1. Computed by scanning indices in
 *            order and numbering each new zero-pattern by first occurrence
 * Range:     u8 n <= 17, u16 n <= 128, u32 n <= 4102, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint32_t A305297_pr[70];
static bool A305297_pr_init = false;

static void A305297_init_primes(void)
{
    if (A305297_pr_init) return;
    int cnt = 0;
    uint32_t c = 1;
    while (cnt < 68) {
        ++c;
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) { ++cnt; A305297_pr[cnt] = c; }
    }
    A305297_pr_init = true;
}

static seq_t A305297_A245612(idx_t n)
{
    if (n == 0) return (seq_t)1;
    int r = 0;
    idx_t prev = 0, bitpos = 1, tmp = n;
    seq_t prod = (seq_t)1;
    while (tmp) {
        if (tmp & 1) {
            ++r;
            idx_t e = bitpos - prev - 1;
            seq_t base = (seq_t)A305297_pr[r + 1];
            for (idx_t k = 0; k < e; ++k) prod = prod * base;
            prev = bitpos;
        }
        ++bitpos;
        tmp >>= 1;
    }
    prod = prod * (seq_t)A305297_pr[r + 1];
    return (prod + (seq_t)1) / (seq_t)2;
}

static seq_t A305297_zero_mask(seq_t x)
{
    seq_t mask = (seq_t)0, bitv = (seq_t)1;
    while (x > (seq_t)0) {
        if (x % 3 == 0) mask += bitv;
        bitv = bitv * 2;
        x = x / 3;
    }
    return mask;
}

static seq_t *A305297_vals = 0;
static seq_t *A305297_cls = 0;
static idx_t A305297_cap = 0;
static idx_t A305297_nvals = 0;
static idx_t A305297_ncls = 0;

seq_t a(idx_t n)
{
    A305297_init_primes();
    if (n >= A305297_cap) {
        idx_t nc = A305297_cap ? A305297_cap : 64;
        while (nc <= n) nc *= 2;
        if (A305297_cap == 0) {
            A305297_vals = mem_new(seq_t, nc);
            A305297_cls = mem_new(seq_t, nc);
        } else {
            A305297_vals = mem_resize(seq_t, A305297_vals, nc);
            A305297_cls = mem_resize(seq_t, A305297_cls, nc);
        }
        A305297_cap = nc;
    }
    while (A305297_nvals <= n) {
        idx_t m = A305297_nvals;
        seq_t mask = A305297_zero_mask(A305297_A245612(m));
        idx_t found = A305297_ncls;
        for (idx_t i = 0; i < A305297_ncls; ++i) {
            if (A305297_cls[i] == mask) { found = i; break; }
        }
        if (found == A305297_ncls) {
            A305297_cls[A305297_ncls] = mask;
            ++A305297_ncls;
        }
        A305297_vals[m] = (seq_t)found + (seq_t)1;
        ++A305297_nvals;
    }
    return A305297_vals[n];
}
