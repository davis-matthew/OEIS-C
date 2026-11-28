/*
 * A158812  Smallest prime factor of entries in A158725(n).
 * https://oeis.org/A158812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least prime factor of A158725(n); search over candidates
 *            (not divisible by 2,3,5,11, non-repdigit, composite) with
 *            memoised results
 * Range:     u8 n <= 12, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool A158812_is_repdigit(seq_t x)
{
    seq_t first = x % 10;
    seq_t t = x / 10;
    while (t > 0) {
        if (t % 10 != first) return false;
        t /= 10;
    }
    return true;
}

/* smallest prime factor of x, x not divisible by 2,3,5,11; returns 0 if x is prime */
static seq_t A158812_spf(seq_t x)
{
    seq_t p = 7;
    while (p <= x / p) {
        if (x % p == 0) return p;
        p += 2;
    }
    return 0;
}

static size_t A158812_len = 0;
static size_t A158812_cap = 0;
static seq_t *A158812_cache = NULL;
static idx_t A158812_last = 0;

static void A158812_append(seq_t v)
{
    if (A158812_len == 0) {
        A158812_cap = 16;
        A158812_cache = mem_new(seq_t, A158812_cap);
    } else if (A158812_len == A158812_cap) {
        A158812_cap <<= 1;
        A158812_cache = mem_resize(seq_t, A158812_cache, A158812_cap);
    }
    A158812_cache[A158812_len++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A158812_len < n) {
        A158812_last++;
        seq_t c = (seq_t)A158812_last;
        seq_t d = c % 10;
        if (!(d == 1 || d == 3 || d == 7 || d == 9)) continue;
        if (c % 3 == 0 || c % 11 == 0) continue;
        if (A158812_is_repdigit(c)) continue;
        seq_t p = A158812_spf(c);
        if (p == 0) continue;
        A158812_append(p);
    }
    return A158812_cache[n - 1];
}
