/*
 * A062014  Duplicate of A057890.
 * https://oeis.org/A062014
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th term (from 0) of numbers whose odd part is a binary
 *            palindrome (a(0)=0); computed by search
 * Range:     i8 n <= 25, i16 n <= 25, i32 n <= 25, i64 n <= 25, i128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool A062014_ok(seq_t x)
{
    if (x == 0) return true;
    seq_t y = x;
    while ((y & 1) == 0) y >>= 1;
    seq_t r = 0;
    seq_t t = y;
    while (t > 0) {
        r = (r << 1) | (t & 1);
        t >>= 1;
    }
    return r == y;
}

static seq_t *A062014_cache = NULL;
static size_t A062014_cnt = 0;
static size_t A062014_cap = 0;

seq_t a(idx_t n)
{
    if (A062014_cache == NULL) {
        A062014_cap = 64;
        A062014_cache = mem_new(seq_t, A062014_cap);
        A062014_cache[0] = 0;
        A062014_cnt = 1;
    }
    while ((idx_t)A062014_cnt <= n) {
        seq_t c = A062014_cache[A062014_cnt - 1] + 1;
        while (!A062014_ok(c)) ++c;
        if (A062014_cnt >= A062014_cap) {
            A062014_cap = A062014_cap * 2;
            A062014_cache = mem_resize(seq_t, A062014_cache, A062014_cap);
        }
        A062014_cache[A062014_cnt] = c;
        ++A062014_cnt;
    }
    return A062014_cache[(size_t)n];
}
