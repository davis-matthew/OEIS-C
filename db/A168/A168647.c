/*
 * A168647  Reverse (palindrome) of A164844.
 * https://oeis.org/A168647
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, base
 * Formula:   T(n,k) = A004086(A164844(n,k)), where A164844(n,k) =
 *            Sum_{i=0..k} 10^i * binomial(n-i-1,n-k-1), T(n,0)=1,
 *            T(n,n)=10^n; a(n) is the row-major flattening of T
 * Range:     u8 n <= 8, u16 n <= 19, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

static seq_t A168647_pow10(idx_t e) {
    seq_t res = 1;
    while (e) {
        res *= 10;
        e--;
    }
    return res;
}

static void A168647_get_row_col(idx_t n, idx_t *row, idx_t *col)
{
    idx_t low = 0;
    idx_t high = n;
    while (low < high) {
        idx_t mid = low + (high - low + 1) / 2;
        idx_t tri = (mid % 2 == 0) ? (mid / 2) * (mid + 1) : mid * ((mid + 1) / 2);
        if (tri <= n)
            low = mid;
        else
            high = mid - 1;
    }
    idx_t t = (low % 2 == 0) ? (low / 2) * (low + 1) : low * ((low + 1) / 2);
    *row = low;
    *col = n - t;
}

static seq_t A168647_A164844_a(idx_t n)
{
    idx_t row, col;
    A168647_get_row_col(n, &row, &col);

    if (col == 0)
        return (seq_t)1;
    if (col == row)
        return A168647_pow10(row);

    seq_t sum = (seq_t)0;
    for (idx_t i = 0; i <= col; ++i) {
        seq_t term10 = A168647_pow10(i);
        idx_t n1 = row - i - 1;
        idx_t k1 = row - col - 1;
        seq_t c = binomial(n1, k1);
        sum += term10 * c;
    }
    return sum;
}

static seq_t A168647_A004086_a(seq_t num) {
    seq_t reversed = 0;
    while (num > 0) {
        reversed = reversed * 10 + num % 10;
        num /= 10;
    }
    return reversed;
}

seq_t a(idx_t n)
{
    return A168647_A004086_a(A168647_A164844_a(n));
}
