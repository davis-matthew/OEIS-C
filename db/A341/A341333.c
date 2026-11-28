/*
 * A341333  Positions of palindromes in the ordering of all 01-words defined
 *          at A341258.
 * https://oeis.org/A341333
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th palindromic word w(k) in the A341258
 *            ordering (w(1)=0, w(2)=1, w(k)=0w(s'(k)) if k in A000201,
 *            1w(t'(k)) if k in A001950); found by linear search
 * Range:     u8 n <= 44, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_u128.h"

static uint64_t A341333_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A341333_bit(uint64_t k)
{
    return (A341333_L(k + 1) - A341333_L(k) == 2) ? 0 : 1;
}

static uint64_t A341333_parent(uint64_t k)
{
    uint64_t L = A341333_L(k);
    if (A341333_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

static bool A341333_is_pal(uint64_t k)
{
    int buf[200];
    int len = 0;
    while (k > 2) {
        buf[len++] = A341333_bit(k);
        k = A341333_parent(k);
    }
    buf[len++] = (k == 1) ? 0 : 1;
    for (int i = 0, j = len - 1; i < j; i++, j--)
        if (buf[i] != buf[j]) return false;
    return true;
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < target) {
        k++;
        if (A341333_is_pal(k)) count++;
    }
    return (seq_t)k;
}
