/*
 * A174215  First differences of A174214.
 * https://oeis.org/A174215
 *
 * Offset:    9    (a(9) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A174214(n+1) - A174214(n), where A174214(9) = 14 and
 *            A174214(n) = A174214(n-1)+1 if gcd(A174214(n-1), n-1-(-1)^n) =
 *            1, else 2*n-4
 * Range:     u8 n <= 120, u16 n <= 120, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: partial, pass, 112 terms through n = 120 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t *A174214_cache = NULL;
static idx_t  A174214_cache_len = 0;
static idx_t  A174214_last = 0;
static const idx_t A174214_OFFSET = 9;

static void A174214_ensure(idx_t needed)
{
    if (needed < A174214_cache_len) return;
    idx_t new_len = needed + 1;
    seq_t *nc = mem_new(seq_t, new_len);
    if (!nc) abort();
    for (idx_t i = 0; i < A174214_cache_len; ++i) nc[i] = A174214_cache[i];
    mem_free(A174214_cache);
    A174214_cache = nc;
    A174214_cache_len = new_len;
}

static seq_t A174214_a(idx_t n)
{
    if (n < A174214_OFFSET) return (seq_t)0;
    A174214_ensure(n);
    if (A174214_last < A174214_OFFSET) {
        A174214_cache[A174214_OFFSET] = (seq_t)14;
        A174214_last = A174214_OFFSET;
    }
    for (idx_t i = A174214_last + 1; i <= n; ++i) {
        seq_t prev = A174214_cache[i - 1];
        idx_t m = (i % 2 == 0) ? i - 2 : i;
        seq_t g = gcd(prev, (seq_t)m);
        if (g == (seq_t)1) {
            A174214_cache[i] = prev + 1;
        } else {
            A174214_cache[i] = ((seq_t)2 * (seq_t)i) - 4;
        }
    }
    if (n > A174214_last) A174214_last = n;
    return A174214_cache[n];
}

seq_t a(idx_t n)
{
    if (n < 9) return (seq_t)0;
    seq_t hi = A174214_a(n + 1);
    seq_t lo = A174214_a(n);
    return hi - lo;
}
