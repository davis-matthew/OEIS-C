/*
 * A048157  a(n)=Sum{T(n,k): k=1,2,...,n}, array T as in A048156.
 * https://oeis.org/A048157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} (k^4 mod n)
 * Range:     u8 n <= 25, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0;
    if (n == 0) return s;
    for (idx_t k = 1; k <= n; k++) {
        unsigned __int128 sq = ((unsigned __int128)k * k) % n;
        uint64_t r = (uint64_t)((sq * sq) % n);
        s += (seq_t)r;
    }
    return s;
}
