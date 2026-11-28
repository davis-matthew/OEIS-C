/*
 * A255654  Partial sums of A247649.
 * https://oeis.org/A255654
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A247649(k), where A247649(k) = number of odd
 *            coefficients of (1+x+x^2+x^3+x^4)^k mod 2
 * Range:     u8 n <= 17, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *ps_cache = NULL;
static size_t ps_cap = 0;
static idx_t ps_done = 0;      /* number of terms computed (indices 0..ps_done-1) */
static uint64_t *ps_bits = NULL;
static size_t ps_words = 0;
static seq_t ps_sum = 0;

seq_t a(idx_t n)
{
    if (n >= ps_done) {
        size_t need = (size_t)n + 1;
        if (need > ps_cap) {
            size_t nc = ps_cap * 2;
            if (nc < need) nc = need;
            if (nc < 64) nc = 64;
            seq_t *t = mem_resize(seq_t, ps_cache, nc);
            if (!t) exit(EXIT_FAILURE);
            ps_cache = t;
            ps_cap = nc;
        }
        size_t wneed = (4 * (size_t)n + 1 + 63) / 64 + 1;
        if (wneed > ps_words) {
            size_t nw = ps_words * 2;
            if (nw < wneed) nw = wneed;
            uint64_t *b = (uint64_t *)realloc(ps_bits, nw * sizeof(uint64_t));
            if (!b) exit(EXIT_FAILURE);
            memset(b + ps_words, 0, (nw - ps_words) * sizeof(uint64_t));
            ps_bits = b;
            ps_words = nw;
        }
        if (ps_done == 0) {
            ps_bits[0] = 1ULL;
            ps_sum = 1;
            ps_cache[0] = ps_sum;
            ps_done = 1;
        }
        while (ps_done <= n) {
            idx_t k = ps_done;
            size_t len = (4 * (size_t)k + 1 + 63) / 64;
            unsigned long long cnt = 0;
            for (size_t i = len; i-- > 0;) {
                uint64_t w = ps_bits[i];
                uint64_t p = i ? ps_bits[i - 1] : 0;
                uint64_t r = w;
                for (unsigned s = 1; s <= 4; ++s)
                    r ^= (w << s) | (p >> (64 - s));
                ps_bits[i] = r;
            }
            for (size_t i = 0; i < len; ++i)
                cnt += (unsigned long long)__builtin_popcountll(ps_bits[i]);
            ps_sum += (seq_t)cnt;
            ps_cache[k] = ps_sum;
            ps_done = k + 1;
        }
    }
    return ps_cache[n];
}
