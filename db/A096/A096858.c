/*
 * A096858  Triangle read by rows in which row n gives the n-set obtained as
 *          the differences {b(n)-b(n-i), 0 <= i <= n-1}, where b() =
 *          A005318().
 * https://oeis.org/A096858
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row r of the triangle is b(r)-b(r-k), k=1..r, with b = A005318
 *            (Conway-Guy: b(m+1) = 2b(m) - b(m - floor(1/2+sqrt(2m))),
 *            b(0)=0, b(1)=1); a(n) is entry k of row r, where r(r-1)/2 < n <=
 *            r(r+1)/2
 * Range:     u8 n <= 47, u16 n <= 157, u32 n <= 596, u64 n <= 2212,
 *            u128 n <= 8516, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    uint64_t r = 1;
    while ((uint64_t)r * (r + 1) / 2 < n) r++;
    uint64_t k = n - r * (r - 1) / 2;
    seq_t *b = mem_new(seq_t, (size_t)(r + 1));
    b[0] = 0;
    if (r >= 1) b[1] = 1;
    for (uint64_t m = 1; m < r; m++) {
        uint64_t q = 1;
        while ((q + 1) * q < 2 * m) q++;
        b[m + 1] = (seq_t)2 * b[m] - b[m - q];
    }
    seq_t res = b[r] - b[r - k];
    mem_free(b);
    return res;
}
