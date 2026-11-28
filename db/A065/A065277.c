/*
 * A065277  A065275 conjugated with A059893, inverse of A065278.
 * https://oeis.org/A065277
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059893(A065275(A059893(n))), where A059893 reverses all
 *            but the leading bit and A065275 is the binary-tree permutation
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A065277_bl(seq_t x) {
    int l = 0;
    while (x != 0) {
        x >>= 1;
        l++;
    }
    return l;
}

static seq_t A065277_rev(seq_t n) {
    if (n == 0) return (seq_t)0;
    int m = A065277_bl(n) - 1;
    seq_t one = 1;
    seq_t prefix = one << m;
    seq_t r = n - prefix;
    seq_t rev = 0;
    for (int i = 0; i < m; ++i) {
        if (((r >> i) & 1) != 0)
            rev |= one << (m - 1 - i);
    }
    return prefix | rev;
}

static seq_t A065277_perm(seq_t n) {
    if (n == 1) return (seq_t)3;
    int len = A065277_bl(n);
    seq_t one = 1;
    int second = (((n >> (len - 2)) & 1) != 0) ? 1 : 0;
    if (second) return n << 1;
    if ((n & 1) == 0) return n >> 1;
    return n + (one << (len - 2));
}

seq_t a(idx_t n) {
    seq_t x = (seq_t)n;
    return A065277_rev(A065277_perm(A065277_rev(x)));
}
