/*
 * A165604  Trisection 3n of A165601.
 * https://oeis.org/A165604
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A165601(3n) = Sum_{i=0..6n+1} J(i, 12n+3), J = Jacobi
 *            symbol
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A165604_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

seq_t a(idx_t n)
{
    uint64_t m = 12 * (uint64_t)n + 3;
    uint64_t max_i = 6 * (uint64_t)n + 1;
    int64_t sum = 0;
    for (uint64_t i = 0; i <= max_i; ++i)
        sum += A165604_jacobi(i, m);
    return (seq_t)sum;
}
