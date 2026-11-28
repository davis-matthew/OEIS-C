/*
 * A100784  Row sums in A100781.
 * https://oeis.org/A100784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = sum of row n of triangle A100781; row r takes the r
 *            smallest unused multiples of r (odd multiples only if r is odd),
 *            found by simulation
 * Range:     u8 n <= 6, u16 n <= 32, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *rs_arr = NULL;
static size_t rs_len = 0, rs_cap = 0;
static unsigned char *rs_used = NULL;
static uint64_t rs_bits = 0;

static void rs_ensure(uint64_t v)
{
    if (v < rs_bits) return;
    uint64_t nb = rs_bits ? rs_bits : 1024;
    while (v >= nb) nb <<= 1;
    unsigned char *p = (unsigned char *)realloc(rs_used, (size_t)(nb >> 3));
    if (!p) abort();
    memset(p + (rs_bits >> 3), 0, (size_t)((nb - rs_bits) >> 3));
    rs_used = p;
    rs_bits = nb;
}

static bool rs_is_used(uint64_t v)
{
    if (v >= rs_bits) return false;
    return (rs_used[v >> 3] >> (v & 7)) & 1;
}

static void rs_mark(uint64_t v)
{
    rs_ensure(v);
    rs_used[v >> 3] |= (unsigned char)(1u << (v & 7));
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (rs_len < (size_t)n) {
        uint64_t r = (uint64_t)rs_len + 1;
        uint64_t step = (r & 1) ? 2 * r : r;
        uint64_t m = r, produced = 0;
        seq_t sum = 0;
        while (produced < r) {
            if (!rs_is_used(m)) {
                rs_mark(m);
                sum += (seq_t)m;
                produced++;
            }
            m += step;
        }
        if (rs_len == rs_cap) {
            rs_cap = rs_cap ? rs_cap * 2 : 64;
            rs_arr = mem_resize(seq_t, rs_arr, rs_cap);
        }
        rs_arr[rs_len++] = sum;
    }
    return rs_arr[n - 1];
}
