/*
 * A145735  Indices of palindromes in A033649.
 * https://oeis.org/A145735
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k+1 where k is the n-th index (offset 0) with A033649(k)
 *            a decimal palindrome; A033649(0)=5,
 *            A033649(k)=A033649(k-1)+reverse(A033649(k-1)); found by
 *            incremental search
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 8, u64 n <= 10, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A145735_rev(seq_t x)
{
    seq_t r = (seq_t)0;
    while (x != (seq_t)0)
    {
        r = r * (seq_t)10 + x % (seq_t)10;
        x = x / (seq_t)10;
    }
    return r;
}

seq_t a(idx_t n)
{
    static unsigned long long found[1024];
    static size_t cnt = 0;
    static bool inited = false;
    static seq_t cur;
    static unsigned long long idx = 0;
    const unsigned long long MAXSTEPS = 200000ULL;

    if (!inited)
    {
        cur = (seq_t)5;
        idx = 0;
        inited = true;
    }
    if (n < 1 || n > 1024) return (seq_t)0;

    while (cnt < (size_t)n)
    {
        if (idx > MAXSTEPS) return (seq_t)0;
        seq_t r = A145735_rev(cur);
        if (r == cur)
        {
            found[cnt++] = idx + 1;
        }
        cur = cur + r;
        idx++;
    }
    return (seq_t)found[(size_t)n - 1];
}
