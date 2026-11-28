/*
 * A129573  Triangle read by rows: A097806 * A129372 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A129573
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = B(n,k) + B(n-1,k), where B = A129372, B(n,k) = 1 if k|n
 *            and n/k is odd, else 0 (B(0,k) = 0); this is A097806 * A129372
 *            with A097806 = Riordan array (1+x,1)
 * Range:     u8 n <= 1275, u16 n <= 1275, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A129573_B(idx_t r, idx_t k)
{
    if (r < 1 || k < 1 || k > r) return 0;
    if (r % k == 0 && ((r / k) & 1)) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - (r - 1) * r / 2;
    int v = A129573_B(r, k) + A129573_B(r - 1, k);
    return (seq_t)v;
}
