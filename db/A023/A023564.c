/*
 * A023564  Convolution of A023531 and A001950.
 * https://oeis.org/A023564
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A023531(k)*A001950(n+1-k), where
 *            A023531(k)=1 iff k=m(m+3)/2 (m>=1), A001950(j)=j+floor(j*phi)
 * Range:     u8 n <= 28, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A001950_a(idx_t n) {
    unsigned __int128 m = (unsigned __int128)n;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    uint64_t lower = (uint64_t)((m + s) / 2);
    return (seq_t)n + (seq_t)lower;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    for (unsigned __int128 m = 1;; m++) {
        unsigned __int128 k = m * (m + 3) / 2;
        if (k > (unsigned __int128)n) break;
        sum += A001950_a((idx_t)((unsigned __int128)n + 1 - k));
    }
    return sum;
}
