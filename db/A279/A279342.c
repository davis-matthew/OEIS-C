/*
 * A279342  a(0) = 1, a(1) = 2, a(2n) = A055938(a(n)), a(2n+1) =
 *          A005187(a(n)).
 * https://oeis.org/A279342
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(0) = 1, a(1) = 2, a(2n) = A055938(a(n)), a(2n+1) =
 *            A005187(a(n))
 * Range:     u8 n <= 127, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static unsigned A279342_pop(seq_t k)
{
    unsigned c = 0;
    while (k > 0) {
        if ((k & 1) != 0) c++;
        k >>= 1;
    }
    return c;
}

static seq_t A005187_a(seq_t m)
{
    seq_t result = 0;
    seq_t p = m;
    while (p > 0) {
        result += p;
        p >>= 1;
    }
    return result;
}

/* number of members of A005187 that are <= x */
static seq_t A279342_count_members(seq_t x)
{
    seq_t lo = 0;
    seq_t hi = x / 2 + 64;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= (x + (seq_t)A279342_pop(mid)) / 2)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo + 1;
}

static seq_t A055938_a(seq_t m)
{
    seq_t x = 0;
    for (;;) {
        seq_t nx = m - 1 + A279342_count_members(x);
        if (nx == x) break;
        x = nx;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    int top = 63;
    while (((n >> top) & 1) == 0) top--;
    seq_t v = (seq_t)2;   /* a(1) */
    for (int i = top - 1; i >= 0; i--) {
        if ((n >> i) & 1)
            v = A005187_a(v);
        else
            v = A055938_a(v);
    }
    return v;
}
