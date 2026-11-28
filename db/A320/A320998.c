/*
 * A320998  Number of pseudo-square convex polyominoes with semiperimeter n.
 * https://oeis.org/A320998
 *
 * Offset:    6    (a(6) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A045618(n-6) - A320999(n), where A045618(m) =
 *            m+5+(m-1)*2^(m+2) (A045618(0)=1) and A320999(n) = Sum_{d|n,
 *            3<=d<=n/2} (n/d-1)*(d-2)
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 30, u64 n <= 61, u128 n <= 124,
 *            big any n
 * Validated: full, pass, 995 terms through n = 1000 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A045618_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t p = pow2(n + 2);
    seq_t mult = ((seq_t)(n - 1)) * p;
    return (seq_t)n + (seq_t)5 + mult;
}

static seq_t A320999_a(idx_t n)
{
    if (n < 6) return 0;
    seq_t result = 0;
    idx_t half = n >> 1;
    for (idx_t d = 1; d <= n / d; ++d) {
        if (n % d == 0) {
            idx_t d1 = d;
            idx_t d2 = n / d;
            if (d1 >= 3 && d1 <= half) {
                seq_t q = (seq_t)(n / d1);
                result += (q - 1) * (seq_t)(d1 - 2);
            }
            if (d2 != d1 && d2 >= 3 && d2 <= half) {
                seq_t q = (seq_t)(n / d2);
                result += (q - 1) * (seq_t)(d2 - 2);
            }
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n < 6) return 0;
    return (seq_t)2 * A045618_a(n - 6) - A320999_a(n);
}
