/*
 * A182046  Squares and cubes arising in A182045.
 * https://oeis.org/A182046
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A182045(n+1) + A182045(n); A182045 built by greedy search
 *            (a(1)=1, sums alternately square and cube, earliest unused
 *            positive term)
 * Range:     u8 n <= 100, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   ipow_i32, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"
#include "../utils/mem.h"

static seq_t A182046_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A182046_floor_cbrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t *A182046_seq = NULL;
static size_t A182046_len = 0;
static size_t A182046_cap = 0;

static void A182046_push(seq_t v)
{
    if (A182046_len == A182046_cap)
    {
        A182046_cap = A182046_cap ? A182046_cap * 2 : 64;
        A182046_seq = mem_resize(seq_t, A182046_seq, A182046_cap);
    }
    A182046_seq[A182046_len++] = v;
}

static bool A182046_used(seq_t v)
{
    for (size_t i = 0; i < A182046_len; ++i)
        if (A182046_seq[i] == v)
            return true;
    return false;
}

static void A182046_extend(size_t n)
{
    if (A182046_len == 0)
        A182046_push((seq_t)1);
    while (A182046_len < n)
    {
        seq_t cur = A182046_seq[A182046_len - 1];
        bool need_square = (A182046_len % 2 == 1);
        seq_t t = need_square ? A182046_floor_sqrt(cur) + 1
                              : A182046_floor_cbrt(cur) + 1;
        seq_t cand;
        for (;;)
        {
            seq_t target = need_square ? t * t : t * t * t;
            if (target > cur)
            {
                cand = target - cur;
                if (cand > 0 && !A182046_used(cand))
                    break;
            }
            ++t;
        }
        A182046_push(cand);
    }
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    A182046_extend((size_t)n + 1);
    return A182046_seq[n - 1] + A182046_seq[n];
}
