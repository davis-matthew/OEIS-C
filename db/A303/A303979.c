/*
 * A303979  Triangle read by rows: T(n,k) is the number of cyclic unimodal
 *          permutations of length n with a peak at position k.
 * https://oeis.org/A303979
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=1..k-1} (-1)^(k+j+1)*A051168(n,j) for n odd,
 *            n>2; for n even, n>2, add (-1)^(k+1)*Sum_{j<k, n-j==2 (mod 4)}
 *            A051168(n/2, j/2). T(1,1)=T(2,1)=T(2,2)=0. Triangle read by
 *            rows, offset 1
 * Range:     u8 n <= 59, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/binomial.h"

static uint64_t A303979_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static int A303979_mobius(uint64_t n)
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
    return (cnt & 1) ? -1 : 1;
}

/* Number of binary Lyndon words with k ones, length h (A051168), 1<=k<=h-1 */
static seq_t A303979_lyndon(uint64_t h, uint64_t k)
{
    uint64_t g = A303979_gcd(h, k);
    seq_t pos = 0, neg = 0;
    for (uint64_t d = 1; d <= g; ++d) {
        if (g % d) continue;
        int mu = A303979_mobius(d);
        if (mu == 0) continue;
        seq_t b = binomial((idx_t)(h / d), (idx_t)(k / d));
        if (mu > 0) pos += b; else neg += b;
    }
    seq_t tot = pos - neg;
    return tot / (seq_t)h;
}

seq_t a(idx_t idx)
{
    uint64_t m = (uint64_t)idx;
    /* find row n with n(n-1)/2 < m <= n(n+1)/2 */
    uint64_t n = (uint64_t)sqrt(2.0 * (double)m);
    if (n < 1) n = 1;
    while (n * (n + 1) / 2 < m) ++n;
    while (n > 1 && (n - 1) * n / 2 >= m) --n;
    uint64_t k = m - n * (n - 1) / 2;

    if (n <= 2) return 0;

    seq_t pos = 0, neg = 0;
    for (uint64_t j = 1; j < k; ++j) {
        seq_t L = A303979_lyndon(n, j);
        if (((k + j + 1) & 1) == 0) pos += L; else neg += L;
    }
    if ((n & 1) == 0) {
        seq_t extra = 0;
        for (uint64_t j = 2; j < k; j += 2) {
            if ((n - j) % 4 == 2) {
                extra += A303979_lyndon(n / 2, j / 2);
            }
        }
        if (((k + 1) & 1) == 0) pos += extra; else neg += extra;
    }
    return pos - neg;
}
