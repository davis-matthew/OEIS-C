/*
 * A290139  a(n) = A225984(n) mod n.
 * https://oeis.org/A290139
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A225984(n) mod n, where A225984(n) = -A225984(n-1) +
 *            A225984(n-2) - A225984(n-3) + A225984(n-5), with A225984(0..4) =
 *            5, -1, 3, -7, 11. The code runs the recurrence on residues mod n
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t _am(seq_t x, seq_t y, seq_t m)
{
    /* (x + y) mod m, with x, y < m and no overflow */
    if (x >= m - y) return x - (m - y);
    return x + y;
}

static seq_t _ng(seq_t x, seq_t m)
{
    return x == 0 ? (seq_t)0 : m - x;
}

static seq_t _red(long long v, seq_t m)
{
    if (v >= 0) return (seq_t)v % m;
    seq_t r = (seq_t)(-v) % m;
    return _ng(r, m);
}

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;
    if (m == 1) return (seq_t)0;
    seq_t w[5];
    w[0] = _red(5, m);
    w[1] = _red(-1, m);
    w[2] = _red(3, m);
    w[3] = _red(-7, m);
    w[4] = _red(11, m);
    if (n < 5) return w[(int)n];
    for (idx_t k = 5; k <= n; ++k) {
        /* w[0]=A(k-5), w[1]=A(k-4), w[2]=A(k-3), w[3]=A(k-2), w[4]=A(k-1) */
        seq_t v = _am(_ng(w[4], m), w[3], m);
        v = _am(v, _ng(w[2], m), m);
        v = _am(v, w[0], m);
        w[0] = w[1];
        w[1] = w[2];
        w[2] = w[3];
        w[3] = w[4];
        w[4] = v;
    }
    return w[4];
}
