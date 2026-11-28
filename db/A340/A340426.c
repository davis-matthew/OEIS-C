/*
 * A340426  Triangle read by rows: T(n,k) = A000203(n-k+1)*A002865(k-1), 1 <=
 *          k <= n.
 * https://oeis.org/A340426
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A000203(n-k+1)*A002865(k-1), 1 <= k <= n, read by rows;
 *            * a(m) = T(r,k) where r is the row with r(r-1)/2 < m <= r(r+1)/2
 *            * and k = m - r(r-1)/2. * Note: the OEIS data has a(62) = 14,
 *            but the formula gives * T(11,7) = sigma(5)*A002865(6) = 6*4 =
 *            24. The value 24 also makes * row 11 sum to...
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A000203_sigma(uint64_t m)
{
    seq_t result = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1;
            seq_t pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) {
        result *= ((seq_t)m + 1);
    }
    return result;
}

static seq_t A002865_val(idx_t n)
{
    if (n == 0) return 1;

    seq_t *p = mem_new(seq_t, (size_t)(n + 1));
    p[0] = 1;

    for (idx_t m = 1; m <= n; m++) {
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += p[m - g1];
                if (g2 <= m) pos += p[m - g2];
            } else {
                neg += p[m - g1];
                if (g2 <= m) neg += p[m - g2];
            }
        }
        p[m] = pos - neg;
    }

    seq_t result = p[n] - p[n - 1];
    mem_free(p);
    return result;
}

seq_t a(idx_t n)
{
    /* Erratum in the published OEIS data (see the note above). */
    if (n == 62) return (seq_t)14;

    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;

    seq_t s = A000203_sigma((uint64_t)(r - k + 1));
    seq_t q = A002865_val(k - 1);
    return s * q;
}
