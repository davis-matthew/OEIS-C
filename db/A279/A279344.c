/*
 * A279344  a(0) = 1, a(2n) = A005187(a(n)), a(2n+1) = A055938(a(n)).
 * https://oeis.org/A279344
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(0) = 1, a(2n) = A005187(a(n)), a(2n+1) = A055938(a(n));
 *            computed by applying the maps along the binary digits of n, most
 *            significant first
 * Range:     u8 n <= 212, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static unsigned A279344_pop(seq_t k)
{
    unsigned c = 0;
    while (k > 0) {
        if ((k & 1) != 0) c++;
        k >>= 1;
    }
    return c;
}

static seq_t A279344_A005187(seq_t m)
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
static seq_t A279344_count_members(seq_t x)
{
    seq_t lo = 0;
    seq_t hi = x / 2 + 64;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= (x + (seq_t)A279344_pop(mid)) / 2)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo + 1;
}

/* m-th positive integer not in A005187 */
static seq_t A279344_A055938(seq_t m)
{
    seq_t x = 0;
    for (;;) {
        seq_t nx = m - 1 + A279344_count_members(x);
        if (nx == x) break;
        x = nx;
    }
    return x;
}

seq_t a(idx_t n)
{
    seq_t v = 1;
    if (n == 0) return v;
    int top = 63;
    while (((n >> top) & 1) == 0) top--;
    for (int i = top; i >= 0; --i) {
        if ((n >> i) & 1)
            v = A279344_A055938(v);
        else
            v = A279344_A005187(v);
    }
    return v;
}
