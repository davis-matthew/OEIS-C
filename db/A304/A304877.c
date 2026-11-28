/*
 * A304877  G.f.: Sum_{k>=0} q(k)^2 * x^k / Sum_{k>=0} q(k)*x^k, where q(n) is
 *          A000009(n).
 * https://oeis.org/A304877
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = (Sum_{k>=0} q(k)^2 x^k) / (Sum_{k>=0} q(k) x^k), q =
 *            A000009; a(n) = q(n)^2 - Sum_{k=1..n} q(k)*a(n-k), a(0) = 1
 * Range:     u8 n <= 17, u16 n <= 40, u32 n <= 107, u64 n <= 321,
 *            u128 n <= 1063, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

/* sign of x^n in Product(1-x^(2m)): +1, -1, or 0 */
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

static seq_t *A304877_q = 0;
static seq_t *A304877_a = 0;
static idx_t A304877_filled = 0;
static idx_t A304877_cap = 0;

seq_t a(idx_t n)
{
    if (n >= A304877_cap) {
        idx_t nc = A304877_cap ? A304877_cap * 2 : 1024;
        if (nc <= n) nc = n + 1;
        if (A304877_q == 0) {
            A304877_q = mem_new(seq_t, nc);
            A304877_a = mem_new(seq_t, nc);
        } else {
            A304877_q = mem_resize(seq_t, A304877_q, nc);
            A304877_a = mem_resize(seq_t, A304877_a, nc);
        }
        A304877_cap = nc;
    }
    while (A304877_filled <= n) {
        idx_t i = A304877_filled, k;
        seq_t pos = 0, neg = 0, sum = 0;
        int e = A000009_e2(i);
        if (e > 0) pos += 1;
        else if (e < 0) neg += 1;
        for (k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g1 > i) break;
            if (k & 1) {
                pos += A304877_q[i - g1];
                if (g2 <= i) pos += A304877_q[i - g2];
            } else {
                neg += A304877_q[i - g1];
                if (g2 <= i) neg += A304877_q[i - g2];
            }
        }
        A304877_q[i] = pos - neg;
        if (i == 0) {
            A304877_a[0] = 1;
        } else {
            for (k = 1; k <= i; k++)
                sum += A304877_q[k] * A304877_a[i - k];
            A304877_a[i] = A304877_q[i] * A304877_q[i] - sum;
        }
        A304877_filled++;
    }
    return A304877_a[n];
}
