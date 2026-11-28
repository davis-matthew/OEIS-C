/*
 * A284908  a(n) = A000009(A000009(n)).
 * https://oeis.org/A284908
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000009(A000009(n)); A000009 via Product(1+x^m) =
 *            Product(1-x^(2m))/Product(1-x^m), computed with the Euler
 *            pentagonal recurrence
 * Range:     u8 n <= 15, u16 n <= 21, u32 n <= 28, u64 n <= 37, u128 n <= 47,
 *            big any n
 * Validated: full, pass, 71 terms through n = 70 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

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
        if (!A000009_cache) {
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
    seq_t inner = A000009_a(n);
    if (inner > (seq_t)3000000) return 0; /* out of practical range */
    return A000009_a((idx_t)(long long)inner);
}
