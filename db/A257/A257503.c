/*
 * A257503  Square array A(row,col) read by antidiagonals: A(1,col) =
 *          A256450(col-1), and for row > 1, A(row,col) =
 *          A255411(A(row-1,col)); Dispersion of factorial base shift A255411
 *          (array transposed).
 * https://oeis.org/A257503
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, tabl
 * Formula:   A(1,col) = A256450(col-1); A(row,col) = A255411(A(row-1,col));
 *            a(n) reads A by antidiagonals (row k, col d+1-k on diagonal d)
 * Range:     u8 n <= 13, u16 n <= 34, u32 n <= 76, u64 n <= 208,
 *            u128 n <= 593, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A257503_has_one(uint64_t m)
{
    uint64_t t = m, b = 2;
    while (t > 0) {
        if (t % b == 1) return true;
        t /= b;
        ++b;
    }
    return false;
}

/* m-th (0-based) number with a 1 digit in factorial base */
static uint64_t A257503_A256450(uint64_t m)
{
    uint64_t c = 1;
    uint64_t cnt = 0;
    for (;; ++c) {
        if (A257503_has_one(c)) {
            if (cnt == m) return c;
            ++cnt;
        }
    }
}

static seq_t A257503_A255411(seq_t x)
{
    int dig[512];
    int k = 0;
    seq_t rem = x;
    while (rem > 0) {
        seq_t div = (seq_t)(k + 2);
        dig[k] = (int)(rem % div);
        rem /= div;
        ++k;
    }
    seq_t result = 0;
    seq_t fact = 2;
    for (int i = 0; i < k; ++i) {
        if (dig[i] != 0)
            result += (seq_t)(dig[i] + 1) * fact;
        fact *= (seq_t)(i + 3);
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) ++d;
    idx_t k = n - d * (d - 1) / 2;   /* row */
    idx_t col = d + 1 - k;
    seq_t v = (seq_t)A257503_A256450((uint64_t)(col - 1));
    for (idx_t r = 1; r < k; ++r)
        v = A257503_A255411(v);
    return v;
}
