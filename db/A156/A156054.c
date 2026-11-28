/*
 * A156054  Triangle read by rows: T(n,k) = 2 + A000009(n) - A000009(k) -
 *          A000009(n-k).
 * https://oeis.org/A156054
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = 2 + A000009(n) - A000009(k) - A000009(n-k), 0 <= k <=
 *            n, read by rows; A000009 via the pentagonal-number recurrence
 * Range:     u8 n <= 505, u16 n <= 1325, u32 n <= 1325, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static int a9_e2(idx_t n)
{
    idx_t m, j;
    if (n & 1) return 0;
    m = n / 2;
    for (j = 0;; j++) {
        idx_t g1 = j * (3 * j - (j > 0 ? 1 : 0)) / 2;
        idx_t g2 = j * (3 * j + 1) / 2;
        if (j == 0) g1 = 0;
        if (g1 > m) break;
        if (g1 == m || g2 == m) return (j & 1) ? -1 : 1;
    }
    return 0;
}

#define A9_CAP 65536

static seq_t a9_cache[A9_CAP];
static idx_t a9_filled = 0;

static seq_t A000009_a(idx_t n)
{
    while (a9_filled <= n && a9_filled < A9_CAP) {
        idx_t i = a9_filled;
        seq_t pos = 0, neg = 0;
        idx_t k;
        int e = a9_e2(i);
        if (e > 0) pos += 1;
        else if (e < 0) neg += 1;
        for (k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            if (k & 1) {
                pos += a9_cache[i - g1];
                if (g2 <= i) pos += a9_cache[i - g2];
            } else {
                neg += a9_cache[i - g1];
                if (g2 <= i) neg += a9_cache[i - g2];
            }
        }
        a9_cache[i] = pos - neg;
        a9_filled++;
    }
    return a9_cache[n];
}

seq_t a(idx_t m)
{
    idx_t r = 0, k;
    seq_t res;
    while (m >= r + 1) {
        m -= r + 1;
        r++;
    }
    k = m;
    res = (seq_t)2 + A000009_a(r);
    res -= A000009_a(k);
    res -= A000009_a(r - k);
    return res;
}
