/*
 * A340424  Triangle read by rows: T(n,k) = A024916(n-k+1)*A002865(k-1), 1 <=
 *          k <= n.
 * https://oeis.org/A340424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A024916(n-k+1)*A002865(k-1), 1<=k<=n, read by rows;
 *            a(N) = T(r,k) with r(r-1)/2 < N <= r(r+1)/2, k = N - r(r-1)/2
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t T340424_A024916(idx_t n)
{
    seq_t res = 0;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t q = (seq_t)(n / k);
        res += ((seq_t)k) * q;
    }
    return res;
}

static seq_t T340424_A002865(idx_t n)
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
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;
    return T340424_A024916(r - k + 1) * T340424_A002865(k - 1);
}
