/*
 * A025123  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A001950 (upper Wythoff sequence), t = A023533.
 * https://oeis.org/A025123
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n-i+1), k = floor((n+1)/2) (fits the
 *            listed terms), s(i) = floor(i*phi^2) (A001950), t(m) = 1 if m+1
 *            is a tetrahedral number j(j+1)(j+2)/6, else 0; computed by
 *            summing over tetrahedral j
 * Range:     u8 n <= 148, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A025123_s(uint64_t i) {
    unsigned __int128 m = (unsigned __int128)i;
    unsigned __int128 r = isqrt_u128(5 * m * m);
    uint64_t lower = (uint64_t)((m + r) / 2);
    return (seq_t)i + (seq_t)lower;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t k = (N + 1) / 2;
    seq_t sum = 0;
    for (uint64_t j = 1;; j++) {
        unsigned __int128 T = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        unsigned __int128 m = T - 1;
        if (m > N) break;
        if (m < 1) continue;
        uint64_t i = N - (uint64_t)m + 1;
        if (i >= 1 && i <= k) sum += A025123_s(i);
    }
    return sum;
}
