/*
 * A060224  Number of orbits of length n under the map whose periodic points
 *          are counted by A047863.
 * https://oeis.org/A060224
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n)*Sum_{d|n} mu(d)*A047863(n/d), where A047863(m) =
 *            Sum_{k=0..m} binomial(m,k)*2^(k*(m-k))
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 9, u64 n <= 14, u128 n <= 20,
 *            big any n
 * Validated: full, pass, 113 terms through n = 113 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/pow2.h"

static seq_t A047863_a(idx_t n)
{
    seq_t sum = 0;
    seq_t bin = 1;
    for (idx_t k = 0; k <= n; ++k) {
        idx_t e = k * (n - k);
        sum += bin * pow2(e);
        if (k < n) {
            bin = bin * (seq_t)(n - k) / (seq_t)(k + 1);
        }
    }
    return sum;
}

static int A060224_mu(idx_t m)
{
    int r = 1;
    for (idx_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n; ++d) {
        if (n % d != 0) continue;
        int mu = A060224_mu(d);
        if (mu == 0) continue;
        seq_t v = A047863_a(n / d);
        if (mu > 0) pos += v; else neg += v;
    }
    return (pos - neg) / (seq_t)n;
}
