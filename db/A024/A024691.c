/*
 * A024691  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = A001950 (upper Wythoff sequence), t = A014306.
 * https://oeis.org/A024691
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s =
 *            A001950, t = A014306 (t(m) = 0 iff m is tetrahedral, else 1)
 * Range:     u8 n <= 28, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 58 (2026-11-21)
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
    idx_t k = (n + 1) / 2;
    seq_t total = 0;
    idx_t i;
    for (i = 1; i <= k; i++) total += A001950_a(i);
    /* subtract terms where n+1-i is a positive tetrahedral number (t = 0) */
    idx_t m;
    for (m = 1;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n) break;
        idx_t idx = n + 1 - (idx_t)T;
        if (idx >= 1 && idx <= k) total -= A001950_a(idx);
    }
    return total;
}
