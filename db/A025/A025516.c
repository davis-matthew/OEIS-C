/*
 * A025516  Index of n-th 2 in A022303.
 * https://oeis.org/A025516
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 2 in A022303, where A022303 is the 1,2
 *            sequence with b(1)=1, b(2)=2, b(3)=1 and b(k) equal to the
 *            length of run k+2; computed by generating A022303 and counting
 *            2's
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A022303_cache = NULL;
static idx_t A022303_cache_len = 0;
static idx_t A022303_cache_cap = 0;
static idx_t A022303_run_idx = 0;
static idx_t A022303_run_rem = 0;
static seq_t A022303_run_value = 0;

static void A022303_init(void)
{
    if (A022303_cache != NULL)
        return;
    A022303_cache_cap = 64;
    A022303_cache = mem_new(seq_t, A022303_cache_cap);
    A022303_cache[0] = (seq_t)1;
    A022303_cache[1] = (seq_t)2;
    A022303_cache[2] = (seq_t)1;
    A022303_cache_len = 3;
    A022303_run_idx = 4;
    A022303_run_value = (seq_t)2;
    A022303_run_rem = (idx_t)A022303_cache[1];
}

static seq_t A022303_a(idx_t n)
{
    A022303_init();
    while (A022303_cache_len < n) {
        if (A022303_cache_len == A022303_cache_cap) {
            A022303_cache = mem_resize(seq_t, A022303_cache, A022303_cache_cap * 2);
            A022303_cache_cap *= 2;
        }
        A022303_cache[A022303_cache_len++] = A022303_run_value;
        if (--A022303_run_rem == 0) {
            ++A022303_run_idx;
            A022303_run_value = ((A022303_run_idx & 1) ? (seq_t)1 : (seq_t)2);
            A022303_run_rem = (idx_t)A022303_cache[A022303_run_idx - 3];
        }
    }
    return A022303_cache[n - 1];
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        ++k;
        if (A022303_a(k) == (seq_t)2)
            ++count;
    }
    return (seq_t)k;
}
