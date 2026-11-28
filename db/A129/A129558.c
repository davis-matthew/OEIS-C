/*
 * A129558  A054523 * A129360.
 * https://oeis.org/A129558
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Sum_{e | r/k} phi(r/(k*e)) * A087003(e) if k | r, else
 *            0, where A087003(e) = mu(e) for odd e and 0 for even e; a(n) =
 *            T(r,k) with n = r*(r-1)/2 + k, 1 <= k <= r
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   totient
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/totient.h"

/* Moebius function on a native integer, returns -1, 0 or 1 */
static int A129558_mu(idx_t m)
{
    int cnt = 0;
    idx_t t = m;
    for (idx_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            t /= p;
            if (t % p == 0)
                return 0;
            cnt++;
        }
    }
    if (t > 1)
        cnt++;
    return (cnt & 1) ? -1 : 1;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n)
        r++;
    idx_t k = n - (r - 1) * r / 2;
    if (r % k != 0)
        return 0;
    idx_t m = r / k;
    seq_t pos = 0, neg = 0;
    for (idx_t e = 1; e <= m; e += 2) {
        if (m % e != 0)
            continue;
        int mu = A129558_mu(e);
        if (mu == 0)
            continue;
        seq_t t = totient(m / e);
        if (mu > 0)
            pos += t;
        else
            neg += t;
    }
    return pos - neg;
}
