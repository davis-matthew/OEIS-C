/*
 * A165605  Trisection 3n+1 of A165601.
 * https://oeis.org/A165605
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A165601(3n+1) = Sum_{i=0..6n+3} J(i,12n+7), J = Jacobi
 *            symbol
 * Range:     u8 n <= 5400, u16 n <= 25997, u32 n <= 26109, u64 n <= 25894,
 *            u128 n <= 26036, big n <= 26116
 * Validated: full, timeout, 26117 terms through n = 26116 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A165605_jacobi(uint64_t a, uint64_t n) {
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
    uint64_t m = 12 * (uint64_t)n + 7;
    uint64_t end = 6 * (uint64_t)n + 3;
    int64_t sum = 0;
    for (uint64_t i = 0; i <= end; ++i) {
        sum += A165605_jacobi(i, m);
    }
    return (seq_t)sum;
}
