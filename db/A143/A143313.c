/*
 * A143313  Triangle read by rows, A130540 * A000012, 1<=k<=n.
 * https://oeis.org/A143313
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n, j|n} sigma(n/j) (partial row sums of
 *            A130540 from the right); a(n) is the triangle read by rows
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A143313_sigma(idx_t m)
{
    seq_t s = 0;
    for (idx_t i = 1; i <= m / i; i++) {
        if (m % i == 0) {
            s += (seq_t)i;
            if (i != m / i)
                s += (seq_t)(m / i);
        }
    }
    return s;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= (unsigned __int128)n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    idx_t k = n - (r - 1) * r / 2;

    seq_t res = 0;
    for (idx_t i = 1; i <= r / i; i++) {
        if (r % i == 0) {
            idx_t j = r / i;
            if (i >= k)
                res += A143313_sigma(j);   /* divisor i, term sigma(r/i) */
            if (j != i && j >= k)
                res += A143313_sigma(i);   /* divisor j, term sigma(r/j) */
        }
    }
    return res;
}
