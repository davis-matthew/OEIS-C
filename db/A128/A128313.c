/*
 * A128313  Moebius transform of A007318 (signed).
 * https://oeis.org/A128313
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = Sum_{d|n, d>=k} mu(n/d) * (-1)^(d-k) * C(d-1,k-1);
 *            A128313 = A054525 * A130595 read by rows, 1 <= k <= n
 * Range:     i8 n <= 59, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A128313_mu(idx_t n)
{
    int cnt = 0;
    for (idx_t p = 2; p <= n / p; ++p) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            ++cnt;
        }
    }
    if (n > 1) ++cnt;
    return (cnt & 1) ? -1 : 1;
}

static seq_t A128313_binom(idx_t m, idx_t j)
{
    if (j > m) return 0;
    if (j > m - j) j = m - j;
    seq_t res = 1;
    for (idx_t i = 0; i < j; ++i) {
        res = res * (seq_t)(m - i) / (seq_t)(i + 1);
    }
    return res;
}

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t c = n - r * (r - 1) / 2;

    seq_t total = 0;
    for (idx_t d = c; d <= r; ++d) {
        if (r % d != 0) continue;
        int mu = A128313_mu(r / d);
        if (mu == 0) continue;
        seq_t b = A128313_binom(d - 1, c - 1);
        if (((d - c) & 1) != 0) b = -b;
        if (mu > 0) total += b;
        else total -= b;
    }
    return total;
}
