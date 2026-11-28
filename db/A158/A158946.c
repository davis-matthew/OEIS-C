/*
 * A158946  Triangle read by rows, A000012(signed) * A145677 * A000012.
 * https://oeis.org/A158946
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{i=1..n} (-1)^(n-i) * ( [k==1] +
 *            [i>=max(k,2)]*(i-1) ), read by rows; i=1 contributes only once
 *            in the k=1 case
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    /* row r (1-based): r(r-1)/2 < n <= r(r+1)/2 */
    uint64_t r = (uint64_t)((sqrt(8.0 * (double)n + 1.0) - 1.0) / 2.0);
    if (r < 1) r = 1;
    while ((unsigned __int128)r * (r + 1) / 2 < n) r++;
    while (r > 1 && (unsigned __int128)(r - 1) * r / 2 >= n) r--;
    uint64_t k = n - (uint64_t)((unsigned __int128)(r - 1) * r / 2);

    uint64_t total = 0;
    if (k == 1 && (r & 1)) total += 1;      /* left border column */
    uint64_t lo = (k < 2) ? 2 : k;
    if (r >= lo) {
        uint64_t m = r - lo + 1;
        total += m / 2;
        if (m & 1) total += lo - 1;
    }
    return (seq_t)total;
}
