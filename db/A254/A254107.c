/*
 * A254107  Transposed dispersion of A055938.
 * https://oeis.org/A254107
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(row,col) = A005187(col) if row = 1, else
 *            A055938(A(row-1,col)); read by antidiagonals A(1,1), A(1,2),
 *            A(2,1), ...; A055938 is computed by binary search on the count
 *            of non-A005187 integers
 * Range:     u8 n <= 34, u16 n <= 120, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: full, pass, 120 terms through n = 120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t D254107_pop(seq_t k)
{
    seq_t c = 0;
    while (k > 0) {
        c += (k & 1);
        k >>= 1;
    }
    return c;
}

static seq_t D254107_f(seq_t k)
{
    seq_t r = 0;
    while (k > 0) {
        r += k;
        k >>= 1;
    }
    return r;
}

static seq_t D254107_cnt(seq_t x)
{
    seq_t k = x / 2;
    for (int i = 0; i < 3; i++)
        k = (x + D254107_pop(k)) / 2;
    while (k > 0 && D254107_f(k) > x)
        k--;
    while (D254107_f(k + 1) <= x)
        k++;
    return k;
}

static seq_t D254107_miss(seq_t x)
{
    return x - D254107_cnt(x);
}

static seq_t D254107_comp(seq_t m)
{
    seq_t lo = m;
    seq_t hi = 2 * m + 2;
    while (D254107_miss(hi) < m) {
        lo = hi + 1;
        hi = hi + hi;
    }
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (D254107_miss(mid) >= m)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t d = 1;
    idx_t before = 0;
    while (before + d < n) {
        before += d;
        d++;
    }
    idx_t k = n - before;
    idx_t row = k;
    idx_t col = d + 1 - k;
    seq_t v = D254107_f((seq_t)col);
    for (idx_t r = 1; r < row; r++)
        v = D254107_comp(v);
    return v;
}
