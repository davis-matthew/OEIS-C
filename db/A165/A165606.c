/*
 * A165606  Trisection 3n+2 of A165601.
 * https://oeis.org/A165606
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A165601(3n+2) = Sum_{i=0..6n+5} J(i, 12n+11), J = Jacobi
 *            symbol
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A165601_jacobi_symbol(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t n_mod8 = n & 7;
            if (n_mod8 == 3 || n_mod8 == 5)
                res = -res;
        }
        uint64_t tmp = a;
        a = n;
        n = tmp;
        if ((a & 3) == 3 && (n & 3) == 3)
            res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

seq_t a(idx_t n)
{
    uint64_t m = 12 * (uint64_t)n + 11;
    uint64_t max_i = 6 * (uint64_t)n + 5;
    int64_t sum = 0;
    for (uint64_t i = 0; i <= max_i; ++i)
        sum += A165601_jacobi_symbol(i, m);
    return (seq_t)sum;
}
