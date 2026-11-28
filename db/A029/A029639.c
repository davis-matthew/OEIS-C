/*
 * A029639  Odd numbers in the (1,2)-Pascal triangle A029635 that are
 *          different from 1.
 * https://oeis.org/A029639
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term (offset 0) of the entries T(r,j) =
 *            C(r,j)+C(r-1,j-1) of the (1,2)-Pascal triangle A029635 that are
 *            odd and not 1; found by scanning rows, using Lucas' theorem for
 *            parity of binomials
 * Range:     u8 n <= 23, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static bool A029639_odd_binom(idx_t n, idx_t k)
{
    return (k & n) == k;
}

seq_t a(idx_t n)
{
    idx_t r = 2;
    idx_t cnt = 0;
    idx_t j = 1;
    bool found = false;
    while (!found) {
        for (j = 1; j < r; ++j) {
            bool p1 = A029639_odd_binom(r, j);
            bool p2 = A029639_odd_binom(r - 1, j - 1);
            if (p1 != p2) {
                if (cnt == n) { found = true; break; }
                ++cnt;
            }
        }
        if (!found) ++r;
    }
    /* Pascal row r-1 in seq_t (wraparound is harmless for unsigned types) */
    seq_t *row = mem_new(seq_t, (size_t)r + 1);
    row[0] = 1;
    for (idx_t i = 1; i <= r - 1; ++i) {
        for (idx_t k = i; k >= 1; --k) {
            row[k] = row[k] + row[k - 1];
        }
    }
    seq_t res = (row[j] + row[j - 1]) + row[j - 1];
    mem_free(row);
    return res;
}
