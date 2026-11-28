/*
 * A127169  Triangle read by rows: cube of A126988.
 * https://oeis.org/A127169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A034718(n/k) if k divides n, else 0 (cube of A126988
 *            under Dirichlet convolution), where A034718(m) = m *
 *            Product_{p^e || m} binomial(e+2,2); triangle read by rows, 1 <=
 *            k <= n
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A034718_g(uint64_t m)
{
    seq_t result = (seq_t)m;
    uint64_t temp = m;
    uint64_t p;
    for (p = 2; p * p <= temp; ++p) {
        if (temp % p == 0) {
            int e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }
            result *= (seq_t)((e + 2) * (e + 1) / 2);
        }
    }
    if (temp > 1)
        result *= 3;
    return result;
}

seq_t a(idx_t n)
{
    idx_t low = 1, high = n;
    while (low < high) {
        idx_t mid = low + (high - low) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n)
            high = mid;
        else
            low = mid + 1;
    }
    idx_t r = low;
    unsigned __int128 prev = (unsigned __int128)(r - 1) * r / 2;
    idx_t c = n - (idx_t)prev;

    if (c == 0 || r % c != 0)
        return 0;
    return A034718_g((uint64_t)(r / c));
}
