/*
 * A024690  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A001950 (upper Wythoff sequence), t = A023533.
 * https://oeis.org/A024690
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k=floor((n+1)/2),
 *            s(i)=floor(i*phi^2) (A001950), t=A023533 (1 if index is
 *            tetrahedral m(m+1)(m+2)/6, else 0); computed by iterating over
 *            tetrahedral numbers T<=n with i=n+1-T
 * Range:     u8 n <= 149, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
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
    idx_t k = (n + 1) / 2;
    for (unsigned __int128 m = 0;; m++) {
        unsigned __int128 T = m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n) break;
        idx_t i = n + 1 - (idx_t)T;
        if (i >= 1 && i <= k) {
            sum += A001950_a(i);
        }
    }
    return sum;
}
