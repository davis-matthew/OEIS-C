/*
 * A128980  A054525 * A129691(unsigned).
 * https://oeis.org/A128980
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) = f(r/k) if k | r, else 0, where f = mu * g
 *            (Dirichlet convolution) and g(n) = prod_{p|n}(p-1) is A129691,
 *            the unsigned inverse of phi. f is multiplicative with f(p) =
 *            p-2, f(p^e) = 0 for e >= 2. Row r satisfies r(r+1)/2 >= n >
 *            r(r-1)/2, and k = n - r(r-1)/2
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A128980_f(idx_t m)
{
    seq_t res = 1;
    idx_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0)
                return 0;
            res *= (seq_t)(p - 2);
            if (res == 0)
                return 0;
        }
    }
    if (m > 1)
        res *= (seq_t)(m - 2);
    return res;
}

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = (idx_t)1 << 32;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - r * (r - 1) / 2;
    if (r % k != 0)
        return 0;
    return A128980_f(r / k);
}
