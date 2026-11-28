/*
 * A049752  a(n) = T(n,n), array T as in A049747.
 * https://oeis.org/A049752
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of (x,y), x,y>=0, gcd(x,y)=1, x^2+y^2 <= 2n^2
 *            (a(0)=0); computed by direct count
 * Range:     u8 n <= 10, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t r2 = (seq_t)2 * (seq_t)n * (seq_t)n;
    seq_t cnt = 2; /* axis directions (1,0) and (0,1) */
    idx_t x = 2 * n; /* current max x with x^2+y^2 <= r2 */
    for (idx_t y = 1; y <= 2 * n; ++y) {
        seq_t y2 = (seq_t)y * (seq_t)y;
        if (y2 > r2) break;
        while ((seq_t)x * (seq_t)x + y2 > r2) --x;
        for (idx_t xx = 1; xx <= x; ++xx) {
            if (gcd((seq_t)xx, (seq_t)y) == 1) ++cnt;
        }
    }
    return cnt;
}
