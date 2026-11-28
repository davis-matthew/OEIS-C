/*
 * A133255  Triangle with a minimum occurrence of prime powers for which the
 *          least common multiple of the rows will give the terms in A003418.
 * https://oeis.org/A133255
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, uned
 * Formula:   T(n,k) = 1 if k=1 or k-1 is not prime, else the largest power of
 *            p=k-1 that is <= n-1; the triangle is read by rows, so a(m) =
 *            T(n,k) with n(n-1)/2 < m <= n(n+1)/2 and k = m - n(n-1)/2
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool tri_is_prime(idx_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (idx_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    /* find row r: smallest r with r(r+1)/2 >= n */
    idx_t lo = 1, hi = 1;
    while (hi * (hi + 1) / 2 < n) hi *= 2;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= n) hi = mid;
        else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - r * (r - 1) / 2;
    if (k == 1) return (seq_t)1;
    idx_t p = k - 1;
    if (!tri_is_prime(p)) return (seq_t)1;
    idx_t lim = r - 1;
    idx_t q = p;
    while (q <= lim / p) q *= p;
    return (seq_t)q;
}
