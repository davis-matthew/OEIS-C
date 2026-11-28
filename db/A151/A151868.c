/*
 * A151868  If A151867 is regarded as a triangle then the rows converge to
 *          this sequence.
 * https://oeis.org/A151868
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A151867(n) + 2*A151867(n+1), where
 *            A151867(0)=A151867(1)=A151867(2)=0 and, for n>=3 with n = 2^i +
 *            j, 0<=j<2^i, A151867(n) = 2*A151867(j) + 2*A151867(j+1), plus 1
 *            if j = 2^i-1
 * Range:     u8 n <= 59, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t A151867_high_pow2(idx_t n)
{
    idx_t p = 1;
    while ((p << 1) <= n) p <<= 1;
    return p;
}

static seq_t *A151867_cache = NULL;
static bool  *A151867_got   = NULL;
static idx_t  A151867_size  = 0;

static void A151867_ensure(idx_t n)
{
    if (n < A151867_size) return;
    idx_t new_size = A151867_size ? A151867_size << 1 : 16;
    while (new_size <= n) new_size <<= 1;
    seq_t *tmp_seq = mem_resize(seq_t, A151867_cache, new_size);
    bool *tmp_bool = (bool *)realloc((void *)A151867_got, (size_t)new_size * sizeof(bool));
    if (!tmp_seq || !tmp_bool) exit(1);
    for (idx_t i = A151867_size; i < new_size; ++i) {
        tmp_seq[i] = 0;
        tmp_bool[i] = false;
    }
    A151867_cache = tmp_seq;
    A151867_got = tmp_bool;
    A151867_size = new_size;
}

static seq_t A151867_a(idx_t n)
{
    if (n < 3) return 0;
    A151867_ensure(n);
    if (A151867_got[n]) return A151867_cache[n];

    idx_t p = A151867_high_pow2(n);
    idx_t j = n - p;

    seq_t val = A151867_a(j);
    val *= 2;
    seq_t t = A151867_a(j + 1);
    val += t * 2;
    if (j == p - 1) val += 1;

    A151867_ensure(n);
    A151867_cache[n] = val;
    A151867_got[n] = true;
    return val;
}

seq_t a(idx_t n)
{
    seq_t x = A151867_a(n);
    seq_t y = A151867_a(n + 1);
    return x * 2 + y * 2;
}
