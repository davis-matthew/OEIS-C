/*
 * A227189  Square array A(n>=0,k>=0) where A(n,k) gives the (k+1)-th part of
 *          the unordered partition which has been encoded in the binary
 *          expansion of n, as explained in A227183. The array is scanned
 *          antidiagonally as A(0,0), A(0,1), A(1,0), A(0,2), A(1,1), etc.
 * https://oeis.org/A227189
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = k-th (0-based) partial sum of T, where T[0]=L[0],
 *            T[i]=L[i]-1 and L are the run lengths of the binary expansion of
 *            n from the LSB (A227183); 0 beyond the last run. Array read by
 *            antidiagonals: idx -> (n,k) with n = idx - d(d+1)/2, k = d - n
 * Range:     u8 n <= 10010, u16 n <= 10010, u32 n <= 10010, u64 n <= 10010,
 *            u128 n <= 10010, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t idx = (uint64_t)n;
    uint64_t lo = 0, hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * (mid + 1) / 2 <= idx) lo = mid; else hi = mid - 1;
    }
    uint64_t d = lo;
    uint64_t row = idx - d * (d + 1) / 2;
    uint64_t col = d - row;

    uint64_t m = row;
    uint64_t cum = 0;
    uint64_t runIndex = 0;
    while (m > 0) {
        uint64_t bit = m & 1ULL;
        uint64_t len = 0;
        while (m > 0 && (m & 1ULL) == bit) {
            len++;
            m >>= 1;
        }
        uint64_t t = len;
        if (runIndex > 0) t -= 1;
        cum += t;
        if (runIndex == col) return (seq_t)cum;
        runIndex++;
    }
    return (seq_t)0;
}
