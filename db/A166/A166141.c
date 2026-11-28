/*
 * A166141  Triangle T(n,k) read by rows. A080304(A126988).
 * https://oeis.org/A166141
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A080304(A126988(n,k)); A126988 entry is r/c if c|r else
 *            0; A080304(0)=0, A080304(m)=m if mu(m)>0 else 1
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t T166141_mu_num(idx_t m)
{
    idx_t temp = m;
    int mu = 1;
    if (m == 1) return 1;
    if ((temp & 1) == 0) {
        temp >>= 1;
        if ((temp & 1) == 0) return 1;
        mu = -mu;
    }
    for (idx_t p = 3; p * p <= temp; p += 2) {
        if (temp % p == 0) {
            temp /= p;
            if (temp % p == 0) return 1;
            mu = -mu;
        }
    }
    if (temp > 1) mu = -mu;
    return (mu > 0) ? m : 1;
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
    if (c == 0 || r % c != 0) return (seq_t)0;
    return (seq_t)T166141_mu_num(r / c);
}
