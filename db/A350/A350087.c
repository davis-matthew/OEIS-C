/*
 * A350087  a(n) = A000032(n)^A000032(n+1) mod A000032(n+2).
 * https://oeis.org/A350087
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = L(n)^L(n+1) mod L(n+2), L = A000032 (Lucas numbers), L(0)
 *            = 2, L(1) = 1, L(k) = L(k-1) + L(k-2)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 44, u64 n <= 91, u128 n <= 90,
 *            big any n
 * Validated: full, pass, 4763 terms through n = 4762 (2026-11-26)
 * Helpers:   mulmod_seq, mulmod_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mulmod_seq.h"
#include "../utils/mulmod_u128.h"

/* Returns the bit width if seq_t is a native wrapping unsigned type, else 0. */
static int A350087_native_bits(void)
{
    seq_t x = 1;
    int i, lim = (int)(8 * sizeof(seq_t));
    for (i = 0; i < lim; i++)
        x <<= 1;
    if (x == 0)
        return lim;
    return 0;
}

static seq_t A350087_generic(idx_t n)
{
    seq_t x = 2, y = 1, t, m, e, b, r;
    idx_t i;
    for (i = 0; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    /* x = L(n), y = L(n+1) */
    m = x + y;
    if (m == 0)
        return 0;
    e = y;
    b = x % m;
    r = 1 % m;
    while (e > 0) {
        if ((e & 1) != 0)
            r = mulmod_seq(r, b, m);
        e >>= 1;
        if (e > 0)
            b = mulmod_seq(b, b, m);
    }
    return r;
}

static seq_t A350087_wide(idx_t n)
{
    unsigned __int128 x = 2, y = 1, t, m, e, b, r;
    idx_t i;
    for (i = 0; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    m = x + y;
    if (m == 0)
        return 0;
    e = y;
    b = x % m;
    r = 1 % m;
    while (e > 0) {
        if ((e & 1) != 0)
            r = mulmod_u128(r, b, m);
        e >>= 1;
        if (e > 0)
            b = mulmod_u128(b, b, m);
    }
    return (seq_t)(uint64_t)r;
}

seq_t a(idx_t n)
{
    int bits = A350087_native_bits();
    if (bits != 0 && bits <= 64)
        return A350087_wide(n);
    return A350087_generic(n);
}
