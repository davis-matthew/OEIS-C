/*
 * A127253  Product of number triangles A127243 and A127248.
 * https://oeis.org/A127253
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(r,r)=1; T(r,r-2) = -t(r)*t(r-1) where
 *            t(m)=A010060(m)=popcount(m) mod 2; else 0 (row r, col c,
 *            n=r(r+1)/2+c)
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t prod_row_of(idx_t n) {
    idx_t low = 0, high = n;
    if (high > 6074000999ULL * 2) high = 6074000999ULL * 2;
    if (high > 4294967296ULL * 2) high = 4294967296ULL * 2;
    while (low < high) {
        idx_t mid = low + (high - low + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= n) low = mid;
        else high = mid - 1;
    }
    return low;
}

seq_t a(idx_t n) {
    idx_t r = prod_row_of(n);
    idx_t base = (idx_t)((unsigned __int128)r * (r + 1) / 2);
    idx_t c = n - base;
    if (c == r) return (seq_t)1;
    if (r >= 2 && c + 2 == r) {
        int t1 = __builtin_popcountll((unsigned long long)r) & 1;
        int t2 = __builtin_popcountll((unsigned long long)(r - 1)) & 1;
        return (seq_t)(-(t1 * t2));
    }
    return (seq_t)0;
}
