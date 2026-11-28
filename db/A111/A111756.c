/*
 * A111756  Greatest common divisors of consecutive terms of A091780.
 * https://oeis.org/A111756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A091780(n+1), A091780(n+2)); A091780 built by greedy
 *            search
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 85 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static inline seq_t A111756_gcd(seq_t a, seq_t b)
{
    while (b != 0)
    {
        seq_t r = a % b;
        a = b;
        b = r;
    }
    return a;
}

static seq_t A091780_a(idx_t n)
{
    static seq_t *seq = NULL;
    static seq_t *used = NULL;
    static size_t seq_cap = 0;
    static size_t used_cap = 0;
    static idx_t seq_len = 0;

    if (!seq)
    {
        seq_cap = 256;
        seq = mem_new(seq_t, seq_cap);
    }
    if (!used)
    {
        used_cap = 256;
        used = mem_new(seq_t, used_cap);
    }

    while (seq_len < n)
    {
        seq_t prev;
        seq_t cand;

        if (seq_len == 0)
        {
            cand = 3;
        }
        else
        {
            prev = seq[seq_len - 1];
            cand = 2;
            for (;; ++cand)
            {
                size_t idx = (size_t)cand;
                if (idx >= used_cap)
                {
                    size_t new_cap = used_cap * 2;
                    if (new_cap < idx + 1)
                        new_cap = idx + 1;
                    used = mem_resize(seq_t, used, new_cap);
                    for (size_t i = used_cap; i < new_cap; ++i)
                        used[i] = 0;
                    used_cap = new_cap;
                }
                if (used[idx]) continue;
                if ((cand & 1) == (prev & 1)) continue;
                if (A111756_gcd(prev, cand) == 1) continue;
                break;
            }
        }

        if (seq_len >= seq_cap)
        {
            seq_cap *= 2;
            seq = mem_resize(seq_t, seq, seq_cap);
        }
        seq[seq_len++] = cand;

        size_t idx = (size_t)cand;
        if (idx >= used_cap)
        {
            size_t new_cap = used_cap * 2;
            if (new_cap < idx + 1)
                new_cap = idx + 1;
            used = mem_resize(seq_t, used, new_cap);
            for (size_t i = used_cap; i < new_cap; ++i)
                used[i] = 0;
            used_cap = new_cap;
        }
        used[idx] = 1;
    }

    return seq[n - 1];
}

seq_t a(idx_t n)
{
    seq_t x = A091780_a(n + 1);
    seq_t y = A091780_a(n + 2);
    return A111756_gcd(x, y);
}
