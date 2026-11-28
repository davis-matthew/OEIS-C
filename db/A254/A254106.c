/*
 * A254106  Inverse permutation to A254105.
 * https://oeis.org/A254106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in the antidiagonal reading of A254105;
 *            found by repeatedly applying the inverse of A055938 (x -> x -
 *            #{k>=1: A005187(k)<=x}) until x is in A005187, then d=row+col-1,
 *            a(n)=d(d-1)/2+row
 * Range:     u8 n <= 41, u16 n <= 718, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A254106_pop(seq_t k)
{
    seq_t c = 0;
    while (k > 0) {
        c += (k & 1);
        k >>= 1;
    }
    return c;
}

static seq_t A254106_f(seq_t k)
{
    seq_t r = 0;
    while (k > 0) {
        r += k;
        k >>= 1;
    }
    return r;
}

static seq_t A254106_cnt(seq_t x)
{
    seq_t k = x / 2;
    for (int i = 0; i < 3; i++)
        k = (x + A254106_pop(k)) / 2;
    while (k > 0 && A254106_f(k) > x)
        k--;
    while (A254106_f(k + 1) <= x)
        k++;
    return k;
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    seq_t col = 1;
    seq_t row = 0;
    for (;;) {
        seq_t k = A254106_cnt(x);
        if (k > 0 && A254106_f(k) == x) {
            row = k;
            break;
        }
        x = x - k;
        col++;
    }
    seq_t d = row + col - 1;
    return d * (d - 1) / 2 + row;
}
