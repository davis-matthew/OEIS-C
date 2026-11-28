/*
 * A092964  Numbers > 1 in A051168, with a(0) = 1.
 * https://oeis.org/A092964
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(h,k) with h = r+4, k = j+2, where (r,j), 0<=j<=r, is
 *            the position of n in the triangle read by rows. T(h,k) = (1/h) *
 *            Sum_{d | gcd(h,k)} mu(d) * C(h/d, k/d) (A051168: binary Lyndon
 *            words with k ones and h-k zeros)
 * Range:     u8 n <= 29, u16 n <= 125, u32 n <= 510, u64 n <= 1274,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"

static uint64_t A092964_gcd(uint64_t x, uint64_t y)
{
    while (y != 0) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static int A092964_mu(uint64_t n)
{
    int cnt = 0;
    if (n <= 1) return 1;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            cnt++;
        }
    }
    if (n > 1) cnt++;
    return (cnt % 2 == 0) ? 1 : -1;
}

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t j = (uint64_t)n - r * (r + 1) / 2;
    uint64_t h = r + 4, k = j + 2;
    uint64_t g = A092964_gcd(h, k);

    seq_t pos = 0, neg = 0;
    for (uint64_t d = 1; d <= g; ++d) {
        if (g % d != 0) continue;
        int mu = A092964_mu(d);
        if (mu == 0) continue;
        seq_t b = binomial((idx_t)(h / d), (idx_t)(k / d));
        if (mu > 0) pos += b; else neg += b;
    }
    seq_t total = pos;
    total -= neg;
    return total / (seq_t)h;
}
