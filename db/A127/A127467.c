/*
 * A127467  Mobius transform of A127466.
 * https://oeis.org/A127467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = k*phi(k)*phi(r/k) if k | r, else 0; a(n) = T(r,k) for
 *            the n-th entry of the triangle read by rows
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127467_phi(idx_t n) {
    seq_t result = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            result *= (seq_t)(p - 1);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)p;
            }
        }
    }
    if (m > 1) result *= (seq_t)(m - 1);
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n) high = mid;
        else low = mid + 1;
    }
    idx_t r = low;
    idx_t start = (idx_t)(((unsigned __int128)r * (r - 1)) / 2);
    idx_t k = n - start;
    if (k == 0 || k > r) return (seq_t)0;
    if (r % k != 0) return (seq_t)0;
    return (seq_t)k * A127467_phi(k) * A127467_phi(r / k);
}
