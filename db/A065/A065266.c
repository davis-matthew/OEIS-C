/*
 * A065266  A065264 conjugated with A059893, inverse of A065265.
 * https://oeis.org/A065266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059893(A065264(A059893(n)))
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A065266_rev(seq_t n)
{
    if (n == 0) return (seq_t)0;
    int m = 0;
    seq_t t = n;
    while ((t >>= 1) != 0) ++m;
    seq_t prefix = (seq_t)1 << m;
    seq_t r = n - prefix;
    seq_t rev = 0;
    for (int i = 0; i < m; ++i) {
        if ((r >> i) & 1)
            rev |= (seq_t)1 << (m - 1 - i);
    }
    return prefix | rev;
}

static seq_t A065266_A065264(seq_t m)
{
    if (m == 3) return (seq_t)1;
    if (m == 1) return (seq_t)2;

    int len = 0;
    seq_t t = m;
    while (t > 0) {
        len++;
        t >>= 1;
    }

    seq_t second = (m >> (len - 2)) & 1;
    if (second == 0) {
        return m << 1;
    }
    if ((m & 1) == 1) {
        return m >> 1;
    }
    seq_t mask = ((seq_t)1 << (len - 1)) - 1;
    seq_t low = m & mask;
    seq_t comp = mask ^ low;
    return ((seq_t)1 << (len - 1)) | comp;
}

seq_t a(idx_t n)
{
    seq_t x = A065266_rev((seq_t)n);
    x = A065266_A065264(x);
    return A065266_rev(x);
}
