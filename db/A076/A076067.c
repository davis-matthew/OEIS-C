/*
 * A076067  Sum of members of n-th group in A076063 divided by n-th composite
 *          number.
 * https://oeis.org/A076067
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (sum of the n members of the n-th group of A076063) /
 *            c(n), c(n) = n-th composite; groups built greedily by search
 *            (n-1 smallest unused numbers, then smallest unused completing a
 *            multiple of c(n))
 * Range:     u8 n <= 7, u16 n <= 50, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *res_cache = NULL;
static size_t res_cap = 0;
static idx_t rows_done = 0;
static idx_t smallest_unused = 1;
static idx_t last_comp = 3;
static uint8_t *used_bits = NULL;
static size_t used_bytes = 0;

static bool is_used_x(idx_t x)
{
    size_t byte = (size_t)(x >> 3);
    if (byte >= used_bytes) return false;
    return (used_bits[byte] >> (x & 7)) & 1;
}

static void mark_used_x(idx_t x)
{
    size_t byte = (size_t)(x >> 3);
    if (byte >= used_bytes) {
        size_t new_len = used_bytes ? used_bytes : 128;
        while (new_len <= byte) new_len <<= 1;
        uint8_t *tmp = (uint8_t *)realloc(used_bits, new_len);
        if (!tmp) exit(1);
        memset(tmp + used_bytes, 0, new_len - used_bytes);
        used_bits = tmp;
        used_bytes = new_len;
    }
    used_bits[byte] |= (uint8_t)(1u << (x & 7));
}

static idx_t next_composite_x(void)
{
    for (;;) {
        last_comp++;
        idx_t m = last_comp;
        for (idx_t d = 2; d * d <= m; ++d)
            if (m % d == 0) return m;
    }
}

seq_t a(idx_t n)
{
    while (rows_done < n) {
        idx_t r = rows_done + 1;
        idx_t comp = next_composite_x();
        seq_t sum = 0;
        idx_t sum_mod = 0;

        for (idx_t i = 0; i + 1 < r; ++i) {
            while (is_used_x(smallest_unused)) smallest_unused++;
            idx_t val = smallest_unused;
            mark_used_x(val);
            sum += (seq_t)val;
            sum_mod = (sum_mod + val) % comp;
            smallest_unused++;
        }
        while (is_used_x(smallest_unused)) smallest_unused++;

        idx_t target = (comp - sum_mod) % comp;
        idx_t cand = smallest_unused;
        idx_t rem = cand % comp;
        idx_t diff = (target >= rem) ? (target - rem) : (target + comp - rem);
        cand += diff;
        while (is_used_x(cand)) cand += comp;
        mark_used_x(cand);
        sum += (seq_t)cand;

        if ((size_t)rows_done >= res_cap) {
            size_t new_cap = res_cap ? res_cap << 1 : 256;
            seq_t *tmp = mem_resize(seq_t, res_cache, new_cap);
            if (!tmp) exit(1);
            res_cache = tmp;
            res_cap = new_cap;
        }
        res_cache[rows_done] = sum / (seq_t)comp;
        rows_done++;
    }
    return res_cache[n - 1];
}
