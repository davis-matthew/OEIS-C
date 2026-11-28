/*
 * A339258  Triangle read by rows T(n,k), (n >= 1, k > = 1), in which row n
 *          has length A000070(n-1) and every column gives A000005, the number
 *          of divisors function.
 * https://oeis.org/A339258
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A000005(A176206(n,k)); row n lists d(n-j) repeated p(j)
 *            times for j = 0..n-1, where p = A000041 (partition numbers) and
 *            d = A000005 (number of divisors). a(n) is the n-th entry reading
 *            rows in order
 * Range:     u8 n <= 10980, u16 n <= 10980, u32 n <= 10980, u64 n <= 10980,
 *            u128 n <= 10980, big any n
 * Validated: full, pass, 10980 terms through n = 10980 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define TRI_MAXK 300

static uint64_t tri_p[TRI_MAXK + 1];
static uint64_t tri_S[TRI_MAXK + 1]; /* prefix sums of p */
static bool tri_init = false;

static void tri_setup(void)
{
    idx_t i, k;
    if (tri_init) return;
    tri_p[0] = 1;
    for (i = 1; i <= TRI_MAXK; i++) {
        uint64_t pos = 0, neg = 0;
        for (k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            if (k & 1) {
                pos += tri_p[i - g1];
                if (g2 <= i) pos += tri_p[i - g2];
            } else {
                neg += tri_p[i - g1];
                if (g2 <= i) neg += tri_p[i - g2];
            }
        }
        tri_p[i] = pos - neg;
    }
    tri_S[0] = tri_p[0];
    for (i = 1; i <= TRI_MAXK; i++) tri_S[i] = tri_S[i - 1] + tri_p[i];
    tri_init = true;
}

static uint64_t tri_tau(uint64_t m)
{
    uint64_t res = 1, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            res *= (e + 1);
        }
    }
    if (m > 1) res *= 2;
    return res;
}

seq_t a(idx_t n)
{
    idx_t total = 0, row = 1, offset, k, prefix;
    tri_setup();
    for (;;) {
        idx_t len = (idx_t)tri_S[row - 1];
        if (total + len >= n) break;
        total += len;
        row++;
    }
    offset = n - total - 1;
    prefix = 0;
    for (k = 0; k < row; k++) {
        idx_t c = (idx_t)tri_p[k];
        if (offset < prefix + c)
            return (seq_t)tri_tau((uint64_t)(row - k));
        prefix += c;
    }
    return (seq_t)0;
}
