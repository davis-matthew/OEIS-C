/*
 * A337209  Triangle read by rows T(n,k), (n >= 1, k > = 1), in which row n
 *          has length A000070(n-1) and every column gives A000203, the sum of
 *          divisors function.
 * https://oeis.org/A337209
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = sigma(A176206(n,k)); row n lists (n-j) repeated p(j)
 *            times for j=0..n-1, so a(n) = sigma(n-j) at the matching
 *            position
 * Range:     u8 n <= 10980, u16 n <= 10980, u32 n <= 10980, u64 n <= 10980,
 *            u128 n <= 10980, big any n
 * Validated: full, pass, 10980 terms through n = 10980 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define TRI_MAXP 300

static uint64_t tri_p[TRI_MAXP + 1];
static bool tri_init = false;

static seq_t A000203_a(uint64_t m)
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

seq_t a(idx_t n)
{
    if (!tri_init) {
        idx_t i, k;
        tri_p[0] = 1;
        for (i = 1; i <= TRI_MAXP; i++) {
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
        tri_init = true;
    }

    /* find row r: length = sum_{j<r} p(j) */
    idx_t rem = n;
    idx_t r = 1;
    uint64_t len = 1;       /* length of row 1 = p(0) */
    while (rem > len) {
        rem -= len;
        len += tri_p[r];
        r++;
    }
    /* find segment j */
    idx_t j = 0;
    while (rem > tri_p[j]) {
        rem -= tri_p[j];
        j++;
    }
    return A000203_a((uint64_t)(r - j));
}
