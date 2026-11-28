/*
 * A132050  Denominator of 2*n*A000111(n-1)/A000111(n): approximations of Pi
 *          using Euler (up/down) numbers.
 * https://oeis.org/A132050
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, easy
 * Formula:   a(n) = denominator(2*n*e(n-1)/e(n)), e(n) = A000111(n) (Euler
 *            up/down numbers)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd.h"

#define A111_MAXN 20005

static seq_t a111_buf0[A111_MAXN];
static seq_t a111_buf1[A111_MAXN];
static seq_t a111_cache[A111_MAXN];
static seq_t *a111_prev = a111_buf0;
static seq_t *a111_cur = a111_buf1;
static size_t a111_done = 0;
static int a111_init = 0;

static seq_t A000111_a(idx_t n)
{
    size_t k, j;
    if (!a111_init) {
        a111_buf0[0] = 1;
        a111_cache[0] = 1;
        a111_done = 0;
        a111_init = 1;
    }
    if (n >= (idx_t)A111_MAXN)
        return 0;
    while (a111_done < (size_t)n) {
        seq_t *t;
        k = a111_done + 1;
        a111_cur[0] = 0;
        for (j = 1; j <= k; j++) {
            a111_cur[j] = a111_cur[j - 1];
            a111_cur[j] += a111_prev[k - j];
        }
        a111_cache[k] = a111_cur[k];
        t = a111_prev;
        a111_prev = a111_cur;
        a111_cur = t;
        a111_done = k;
    }
    return a111_cache[(size_t)n];
}

seq_t a(idx_t n)
{
    seq_t en = A000111_a(n);
    seq_t em = A000111_a(n - 1);
    seq_t g1 = gcd(en, em);
    seq_t d = en / g1;
    seq_t g2 = gcd(d, (seq_t)n * 2);
    return d / g2;
}
