/*
 * A020906  Triangle where n-th row is the first n terms of the sequence in
 *          reverse order, starting with a(1) = 1 and a(2) = 2.
 * https://oeis.org/A020906
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(1)=1, a(2)=2; for n>2 with n = r(r-1)/2 + k, 1<=k<=r: a(n) =
 *            a(r-k+1) (row r is the first r terms reversed)
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n) {
    while (n > 2) {
        uint64_t r = (uint64_t)sqrt(2.0 * (double)n);
        if (r < 1) r = 1;
        while (r > 1 && (unsigned __int128)r * (r - 1) / 2 >= n) r--;
        while ((unsigned __int128)r * (r + 1) / 2 < n) r++;
        uint64_t k = n - (uint64_t)((unsigned __int128)r * (r - 1) / 2);
        n = r - k + 1;
    }
    return (seq_t)(n == 1 ? 1 : 2);
}
