/*
 * A127970  Number triangle A127967 modulo 2.
 * https://oeis.org/A127970
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = A127967(n) mod 2; with row r, column c = n - r(r+1)/2:
 *            a(n) = binomial(r - c/2, c/2) mod 2 if c even; else 1 if c == r,
 *            else 0. binomial(N,K) is odd iff (K & N) == K (Lucas)
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t low = 0, high = n;
    while (low < high) {
        idx_t mid = low + (high - low + 1) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t <= (unsigned __int128)n)
            low = mid;
        else
            high = mid - 1;
    }
    idx_t r = low;
    unsigned __int128 off = (unsigned __int128)r * (r + 1) / 2;
    idx_t c = n - (idx_t)off;

    if (c & 1)
        return (seq_t)(c == r ? 1 : 0);
    idx_t m = c >> 1;
    idx_t N = r - m;
    return (seq_t)(((m & N) == m) ? 1 : 0);
}
