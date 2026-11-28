/*
 * A025115  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A005408 (odd natural numbers), t = A023533.
 * https://oeis.org/A025115
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..floor((n-1)/2)} (2*j+1) * A023533(n+1-j), i.e.
 *            sum of A005408(j) over j with n+1-j tetrahedral, 0 <= j <=
 *            floor((n-1)/2)
 * Range:     u8 n <= 164, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t jmax = (n - 1) / 2;
    idx_t top = n + 1;
    seq_t sum = 0;
    for (uint64_t m = 1; ; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)top) break;
        idx_t j = top - (idx_t)T;
        if (j <= jmax) {
            sum += (seq_t)j * 2 + 1;
        }
    }
    return sum;
}
