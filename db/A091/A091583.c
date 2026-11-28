/*
 * A091583  Number of partitions of the n-th decimal palindrome into distinct
 *          integers.
 * https://oeis.org/A091583
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000009(A002113(n)); A000009 via Euler pentagonal
 *            recurrence a(n) = e(n) + Sum_{k>=1}
 *            (-1)^(k+1)*(a(n-k(3k-1)/2)+a(n-k(3k+1)/2)), A002113 = n-th
 *            base-10 palindrome
 * Range:     u8 n <= 12, u16 n <= 17, u32 n <= 33, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static idx_t A002113_pal(idx_t n)
{
    if (n <= 1) return 0;
    idx_t m = n - 1;
    unsigned d = 1;
    idx_t pw = 1;
    for (;;) {
        unsigned h = (d + 1) / 2;
        unsigned i;
        pw = 1;
        for (i = 1; i < h; i++) pw *= 10;
        idx_t cnt = 9 * pw;
        if (m <= cnt) break;
        m -= cnt;
        d++;
    }
    idx_t half = pw + (m - 1);
    idx_t res = half;
    idx_t t = (d % 2 == 1) ? half / 10 : half;
    while (t > 0) {
        res = res * 10 + (t % 10);
        t /= 10;
    }
    return res;
}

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

static seq_t *A000009_cache = 0;
static idx_t A000009_cap = 0;
static idx_t A000009_filled = 0;

static seq_t A000009_a(idx_t n)
{
    if (n >= A000009_cap) {
        idx_t nc = A000009_cap ? A000009_cap : 1024;
        while (nc <= n) nc *= 2;
        if (A000009_cache == 0) {
            A000009_cache = mem_new(seq_t, nc);
        } else {
            A000009_cache = mem_resize(seq_t, A000009_cache, nc);
        }
        A000009_cap = nc;
    }
    while (A000009_filled <= n) {
        idx_t i = A000009_filled;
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
                pos += A000009_cache[i - g1];
                if (g2 <= i) pos += A000009_cache[i - g2];
            } else {
                neg += A000009_cache[i - g1];
                if (g2 <= i) neg += A000009_cache[i - g2];
            }
        }
        A000009_cache[i] = pos - neg;
        A000009_filled++;
    }
    return A000009_cache[n];
}

seq_t a(idx_t n)
{
    return A000009_a(A002113_pal(n));
}
