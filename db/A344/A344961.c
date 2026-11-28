/*
 * A344961  a(n) is the number of runs in the n-th word in A341258.
 * https://oeis.org/A344961
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of runs (maximal blocks of equal digits) in the
 *            word w(n) of A341258, where w(1)=0, w(2)=1, w(k)=0w(s'(k)) if k
 *            in A000201, w(k)=1w(t'(k)) if k in A001950
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344961_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344961_bit(uint64_t k)
{
    return (A344961_L(k + 1) - A344961_L(k) == 2) ? 0 : 1;
}

static uint64_t A344961_parent(uint64_t k)
{
    uint64_t L = A344961_L(k);
    if (A344961_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    uint64_t runs = 1;
    int prev = -1;
    while (k > 2) {
        int d = A344961_bit(k);
        if (prev >= 0 && d != prev) runs++;
        prev = d;
        k = A344961_parent(k);
    }
    int d = (k == 1) ? 0 : 1;
    if (prev >= 0 && d != prev) runs++;
    return (seq_t)runs;
}
