/*
 * A274307  Numbers n such that n^2 is a term of A274306.
 * https://oeis.org/A274307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s * Product_{j=1..k-1} (2j^2+2j+1), where k =
 *            A001652(n-1) (k = 6k' - k'' + 2, k(0)=0, k(1)=3) and s =
 *            sqrt(2k^2+2k+1) (s = 6s' - s'', s(0)=1, s(1)=5). This uses
 *            4j^4+1 = (2j^2-2j+1)(2j^2+2j+1)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 2, u128 n <= 2,
 *            big any n
 * Validated: partial, pass, 3 terms through n = 3 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t k0 = 0, s0 = 1;
    seq_t k1 = 3, s1 = 5;
    seq_t k, s;
    if (n <= 1) return (seq_t)1;
    if (n == 2) { k = k1; s = s1; }
    else {
        k = k1; s = s1;
        for (idx_t i = 2; i + 1 <= n; i++) {
            k = 6 * k1 - k0 + 2;
            s = 6 * s1 - s0;
            k0 = k1; k1 = k;
            s0 = s1; s1 = s;
        }
    }
    seq_t r = s;
    for (seq_t j = 1; j < k; j++)
        r *= 2 * j * j + 2 * j + 1;
    return r;
}
