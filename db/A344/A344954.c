/*
 * A344954  Positions of words in A341258 in which the first digit = last
 *          digit.
 * https://oeis.org/A344954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index k of the n-th word w(k) of A341258 whose first
 *            digit equals its last digit; found by scanning k=1,2,3,... using
 *            the Wythoff-based parent map
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344954_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344954_bit(uint64_t k)
{
    return (A344954_L(k + 1) - A344954_L(k) == 2) ? 0 : 1;
}

static uint64_t A344954_parent(uint64_t k)
{
    uint64_t L = A344954_L(k);
    if (A344954_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

static int A344954_match(uint64_t k)
{
    int first;
    uint64_t r = k;
    if (k == 1) first = 0;
    else if (k == 2) first = 1;
    else first = A344954_bit(k);
    while (r > 2) r = A344954_parent(r);
    return first == (r == 2 ? 1 : 0);
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t cnt = 0;
    uint64_t target = (uint64_t)n;
    while (cnt < target) {
        k++;
        if (A344954_match(k)) cnt++;
    }
    return (seq_t)k;
}
