/*
 * A129571  A129360 * A007318.
 * https://oeis.org/A129571
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A129571 = A129360 * A007318 as lower triangular matrices: T(r,c)
 *            = Sum_{k=c..r, k|r} A087003(r/k) * binomial(k-1,c-1), 1<=c<=r,
 *            where A087003(m) = 0 for even m, mu(m) for odd m. Read by rows
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial, isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/isqrt.h"

/* mu(j) for odd j, 0 for even j (A087003) */
static int A129571_a087003(idx_t j)
{
    if ((j & 1) == 0) return 0;
    int cnt = 0;
    idx_t t = j;
    for (idx_t d = 3; d <= t / d; d += 2) {
        if (t % d == 0) {
            t /= d;
            if (t % d == 0) return 0;
            cnt++;
        }
    }
    if (t > 1) cnt++;
    return (cnt & 1) ? -1 : 1;
}

seq_t a(idx_t n)
{
    idx_t r = isqrt(2 * n);
    if (r < 1) r = 1;
    while (r * (r + 1) / 2 < n) r++;
    while (r > 1 && (r - 1) * r / 2 >= n) r--;
    idx_t c = n - (r - 1) * r / 2;

    seq_t pos = 0, neg = 0;
    for (idx_t k = c; k <= r; k++) {
        if (r % k != 0) continue;
        int m = A129571_a087003(r / k);
        if (m == 0) continue;
        seq_t b = binomial(k - 1, c - 1);
        if (m > 0) pos += b;
        else neg += b;
    }
    return pos - neg;
}
