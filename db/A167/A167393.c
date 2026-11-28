/*
 * A167393  Characteristic function of the range of A000009.
 * https://oeis.org/A167393
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n is a value of A000009 (partitions into distinct
 *            parts), else 0. A000009 via Euler's pentagonal recurrence (see
 *            A9 below); A000009 is nondecreasing, so scan k = 0, 1, ... until
 *            A000009(k) >= n
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static int A000009_e2(idx_t n)
{
    idx_t m, j;
    if (n & 1) return 0;
    m = n / 2;
    for (j = 0;; j++) {
        idx_t g1 = (j == 0) ? 0 : j * (3 * j - 1) / 2;
        idx_t g2 = j * (3 * j + 1) / 2;
        if (g1 > m) break;
        if (g1 == m || g2 == m) return (j & 1) ? -1 : 1;
    }
    return 0;
}

#define A9_CAP 4096

static seq_t a9_cache[A9_CAP];
static idx_t a9_filled = 0;

static seq_t A000009_a(idx_t n)
{
    while (a9_filled <= n && a9_filled < A9_CAP) {
        idx_t i = a9_filled;
        seq_t pos = 0, neg = 0;
        idx_t k;
        int e = A000009_e2(i);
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

seq_t a(idx_t n)
{
    idx_t k;
    seq_t prev = 0;
    for (k = 0; k < A9_CAP; k++) {
        seq_t v = A000009_a(k);
        if (k > 0 && v < prev) return 0; /* overflow wrap guard */
        if (v == (seq_t)n) return 1;
        if (v > (seq_t)n) return 0;
        prev = v;
    }
    return 0;
}
