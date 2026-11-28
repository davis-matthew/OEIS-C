/*
 * A100785  Arithmetic mean of rows in A100781.
 * https://oeis.org/A100785
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (sum of row n of A100781)/n; rows built by greedy search
 *            (row r: first r unused multiples of r, odd multiples only if r
 *            odd)
 * Range:     u8 n <= 10, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static unsigned char *A100785_used = NULL;
static size_t A100785_bits = 0;
static seq_t *A100785_means = NULL;
static size_t A100785_rows = 0;
static size_t A100785_cap = 0;

static bool A100785_is_used(uint64_t v)
{
    if (v >= A100785_bits) return false;
    return (A100785_used[v >> 3] >> (v & 7)) & 1;
}

static void A100785_mark(uint64_t v)
{
    if (v >= A100785_bits) {
        size_t nb = A100785_bits ? A100785_bits : 1024;
        while (v >= nb) nb <<= 1;
        unsigned char *p = (unsigned char *)realloc(A100785_used, nb >> 3);
        if (!p) abort();
        memset(p + (A100785_bits >> 3), 0, (nb - A100785_bits) >> 3);
        A100785_used = p;
        A100785_bits = nb;
    }
    A100785_used[v >> 3] |= (unsigned char)(1u << (v & 7));
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A100785_rows < n) {
        uint64_t r = (uint64_t)A100785_rows + 1;
        uint64_t step = (r & 1) ? 2 * r : r;
        uint64_t m = r;
        uint64_t produced = 0;
        seq_t q = 0, rem = 0;
        seq_t rr = (seq_t)r;
        while (produced < r) {
            if (!A100785_is_used(m)) {
                A100785_mark(m);
                seq_t mv = (seq_t)m;
                q += mv / rr;
                rem += mv % rr;
                q += rem / rr;
                rem %= rr;
                ++produced;
            }
            m += step;
        }
        if (A100785_rows == A100785_cap) {
            A100785_cap = A100785_cap ? A100785_cap * 2 : 64;
            A100785_means = mem_resize(seq_t, A100785_means, A100785_cap);
        }
        A100785_means[A100785_rows++] = q;
    }
    return A100785_means[n - 1];
}
