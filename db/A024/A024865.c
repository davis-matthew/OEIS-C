/*
 * A024865  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A000027, t = A023533.
 * https://oeis.org/A024865
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor(n/2)} j*t(n-j+1), t = A023533 (t(m)=1 iff
 *            m is tetrahedral m(m+1)(m+2)/6); computed by iterating
 *            tetrahedral numbers T in [n-k+1, n], adding n+1-T
 * Range:     u8 n <= 307, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 4999 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t k = N / 2;
    uint64_t lo = N - k + 1;
    seq_t sum = 0;
    for (uint64_t m = 0;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)N) break;
        uint64_t t = (uint64_t)T;
        if (t >= lo) {
            sum += (seq_t)(N + 1 - t);
        }
    }
    return sum;
}
