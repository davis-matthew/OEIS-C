/*
 * A344962  a(n) is the position in A341258 of the reversal of the n-th word
 *          in A341258.
 * https://oeis.org/A344962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = position of reverse(w(n)) in the word list w(1)=0,
 *            w(2)=1, w(k)=0w(s'(k)) if k in A000201, 1w(t'(k)) if k in
 *            A001950; computed by walking w(n)'s parent chain and rebuilding
 *            the reversed word with k -> floor((k+1)*phi) (+k+1 for digit 1)
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344962_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344962_bit(uint64_t k)
{
    return (A344962_L(k + 1) - A344962_L(k) == 2) ? 0 : 1;
}

static uint64_t A344962_parent(uint64_t k)
{
    uint64_t L = A344962_L(k);
    if (A344962_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    int d[200];
    int len = 0;
    uint64_t k = (uint64_t)n;
    while (k > 2) {
        d[len++] = A344962_bit(k);
        k = A344962_parent(k);
    }
    d[len++] = (k == 1) ? 0 : 1;

    uint64_t r = (d[0] == 0) ? 1 : 2;
    for (int i = 1; i < len; i++) {
        uint64_t l = A344962_L(r + 1);
        if (d[i] == 0) r = l;
        else r = l + r + 1;
    }
    return (seq_t)r;
}
