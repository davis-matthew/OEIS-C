/*
 * A171825  Trajectory of 1 under repeated application of i -> A171823(i).
 * https://oeis.org/A171825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; a(n) = A171823(a(n-1)), where the decimal digits (0/1)
 *            of a(n-1) are read as a binary word: with X = number of bits, Y
 *            = number of 0's and Z = number of 1's, the result is bin(X)
 *            bin(Y) bin(Z) written as a decimal string of 0's and 1's.
 *            Iterated directly; once the trajectory repeats a v...
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 20, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* append binary representation of val (at least one digit) as decimal 0/1 digits */
static seq_t A171825_append(seq_t acc, unsigned val)
{
    int len = 0;
    unsigned t = val;
    while (t) { len++; t >>= 1; }
    if (len == 0) len = 1;
    for (int i = len - 1; i >= 0; --i)
        acc = acc * 10 + (seq_t)((val >> i) & 1u);
    return acc;
}

/* one step: v is a decimal string of 0/1 digits, interpreted as a binary word */
static seq_t A171825_step(seq_t v)
{
    unsigned bits = 0, ones = 0;
    seq_t t = v;
    while (t > 0) {
        if ((int)(t % 10) != 0) ones++;
        bits++;
        t /= 10;
    }
    unsigned zeros = bits - ones;
    seq_t r = 0;
    r = A171825_append(r, bits);
    r = A171825_append(r, zeros);
    r = A171825_append(r, ones);
    return r;
}

seq_t a(idx_t n)
{
    seq_t v = 1;          /* a(1) */
    seq_t p1 = 0, p2 = 0; /* a(i-1), a(i-2) */
    bool h1 = false, h2 = false;
    for (idx_t i = 1; i < n; ++i) {
        /* v = a(i) */
        if (h2 && v == p2) {
            /* period 2 from here: a(j) = a(i) when j - i is even */
            return ((n - i) % 2 == 0) ? v : p1;
        }
        if (h1 && v == p1) return v; /* fixed point */
        p2 = p1; h2 = h1;
        p1 = v;  h1 = true;
        v = A171825_step(v);
    }
    return v;
}
