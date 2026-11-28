/*
 * A025074  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023532, t = A001950 (upper Wythoff sequence).
 * https://oeis.org/A025074
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(N-i+1), N = n+1, k = floor(N/2), s(i)
 *            = A023532(i) (0 iff 8i+9 is a square, else 1), t(j) = j +
 *            floor(j*phi) = A001950(j)
 * Range:     u8 n <= 18, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A001950_t(uint64_t j) {
    unsigned __int128 m = j;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    return (uint64_t)(m + (m + s) / 2);
}

static int A023532_s(uint64_t i) {
    unsigned __int128 v = (unsigned __int128)8 * i + 9;
    unsigned __int128 r = isqrt_u128(v);
    return r * r == v ? 0 : 1;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n + 1;
    uint64_t k = N / 2;
    seq_t sum = 0;
    for (uint64_t i = 1; i <= k; i++) {
        if (A023532_s(i))
            sum += (seq_t)A001950_t(N - i + 1);
    }
    return sum;
}
