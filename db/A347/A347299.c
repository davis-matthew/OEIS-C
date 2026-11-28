/*
 * A347299  Lengths of successive rows when the Inventory Sequence A342585 is
 *          written as a triangle.
 * https://oeis.org/A347299
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n) = A343880(n) - A343880(n-1) for n > 1, where
 *            A343880 lists the positions of the 0's in A342585; computed by
 *            simulating the inventory sequence
 * Range:     u8 n <= 151, u16 n <= 9465, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A347299_zero_pos(idx_t n)
{
    static idx_t *freq = NULL;
    static size_t freq_cap = 0;
    static idx_t *zeros = NULL;
    static size_t zeros_cnt = 0, zeros_cap = 0;
    static idx_t pos = 0;
    static size_t seg_i = 0;

    if (!freq) {
        freq_cap = 64;
        freq = (idx_t*)calloc(freq_cap, sizeof(idx_t));
        zeros_cap = 64;
        zeros = (idx_t*)malloc(zeros_cap * sizeof(idx_t));
    }

    while (zeros_cnt < (size_t)n) {
        idx_t cnt = (seg_i < freq_cap) ? freq[seg_i] : 0;
        if ((size_t)cnt >= freq_cap) {
            size_t new_cap = freq_cap;
            while (new_cap <= (size_t)cnt) new_cap <<= 1;
            idx_t *tmp = (idx_t*)realloc(freq, new_cap * sizeof(idx_t));
            for (size_t i = freq_cap; i < new_cap; ++i) tmp[i] = 0;
            freq = tmp;
            freq_cap = new_cap;
        }
        ++freq[(size_t)cnt];
        ++pos;
        if (cnt == 0) {
            if (zeros_cnt >= zeros_cap) {
                zeros_cap <<= 1;
                zeros = (idx_t*)realloc(zeros, zeros_cap * sizeof(idx_t));
            }
            zeros[zeros_cnt++] = pos;
            seg_i = 0;
        } else {
            ++seg_i;
        }
    }
    return zeros[(size_t)(n - 1)];
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    idx_t hi = A347299_zero_pos(n);
    idx_t lo = A347299_zero_pos(n - 1);
    return (seq_t)(hi - lo);
}
