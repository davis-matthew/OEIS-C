/*
 * A025124  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A001950 (upper Wythoff sequence), t = A014306.
 * https://oeis.org/A025124
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n-i+1), k = ceil(n/2), s = A001950,
 *            t(m) = A014306(m+1)
 * Range:     u8 n <= 28, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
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

static unsigned __int128 A014306_tet(idx_t m) {
    unsigned __int128 p = (unsigned __int128)m * (m + 1);
    p *= (m + 2);
    return p / 6;
}

static int A014306_a(idx_t n) {
    idx_t low = 0, high = 1;
    unsigned __int128 nn = (unsigned __int128)n;
    while (A014306_tet(high) <= nn) high <<= 1;
    while (low <= high) {
        idx_t mid = low + ((high - low) >> 1);
        unsigned __int128 v = A014306_tet(mid);
        if (v == nn) return 0;
        else if (v < nn) low = mid + 1;
        else {
            if (mid == 0) break;
            high = mid - 1;
        }
    }
    return 1;
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A014306_a(n - i + 2))
            sum += A001950_a(i);
    }
    return sum;
}
