/*
 * A228814  Triangle read by rows T(n,k), n>=1, k>=1, in which column k starts
 *          in row A002620(k+1). If k is odd the column k lists j's
 *          interleaved with (k-1)/2 zeros, where j = (k+1)/2. Otherwise, if k
 *          is even the column k lists the positive integers but starting from
 *          k/2+1, interleaved with (k-2)/2 zeros.
 * https://oeis.org/A228814
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row r has length A055086(r) = floor(sqrt(4r+1))-1; with m =
 *            ceil(k/2), T(r,k) = m if k odd and m | r, T(r,k) = r/m if k even
 *            and m | r, else T(r,k) = 0
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t pos = n;
    idx_t r = 1;
    idx_t s = 1;
    idx_t L;
    for (;;) {
        idx_t x = 4 * r + 1;
        while ((s + 1) * (s + 1) <= x)
            s++;
        L = s - 1;
        if (pos <= L)
            break;
        pos -= L;
        r++;
    }
    /* pos-th term (1-based) of row r */
    idx_t m = (pos + 1) / 2;
    if (r % m != 0)
        return (seq_t)0;
    if (pos & 1)
        return (seq_t)m;
    return (seq_t)(r / m);
}
