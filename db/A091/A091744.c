/*
 * A091744  Fourth column (m=3) of triangle A060063 divided by 9.
 * https://oeis.org/A091744
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = T(n,3)/9, where T(n,m) = A060063(n,m) are the
 *            coefficients of p(n,x) = x*(1-x)^2*p''(n-1,x) +
 *            (1+6*(n-1)*x+(5-6*n)*x^2)*p'(n-1,x) +
 *            (3*n-2)*(1+(3*n-2)*x)*p(n-1,x), p(0,x) = 1. For fixed-width
 *            seq_t the division by 9 is exact, so it is done by multiplying
 *            by the inverse of 9 mod 2^w
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A091744_is_fixed_width(void)
{
    seq_t p = 1;
    int i;
    for (i = 0; i < 300; ++i) {
        p += p;
        if (p == 0) return true;
    }
    return false;
}

static seq_t A091744_inv9(void)
{
    seq_t x = 1; /* inverse of 9 mod 8 */
    int i;
    for (i = 0; i < 8; ++i) {
        seq_t t = (seq_t)9 * x;
        t = (seq_t)2 - t;
        x = x * t;
    }
    return x;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, N + 2);
    seq_t *cur  = mem_new(seq_t, N + 2);
    size_t plen = 1;
    prev[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        size_t len = r + 1;
        seq_t m  = (seq_t)(3 * r - 2);
        seq_t c6 = (seq_t)(6 * (r - 1));
        seq_t c5 = (seq_t)(6 * r - 5);
        for (size_t k = 0; k < len; ++k) {
            seq_t pos = 0, neg = 0, t;
            if (k + 1 < plen) {
                t = prev[k + 1] * (seq_t)(k + 1);
                pos += t * (seq_t)k;
                pos += t;
            }
            if (k < plen) {
                t = prev[k];
                if (k >= 2) neg += t * (seq_t)k * (seq_t)(k - 1) * 2;
                pos += t * (seq_t)k * c6;
                pos += t * m;
            }
            if (k >= 1 && (k - 1) < plen) {
                t = prev[k - 1];
                if (k >= 3) pos += t * (seq_t)(k - 1) * (seq_t)(k - 2);
                neg += t * (seq_t)(k - 1) * c5;
                pos += t * m * m;
            }
            cur[k] = pos - neg;
        }
        seq_t *tmp = prev; prev = cur; cur = tmp;
        plen = len;
    }
    seq_t v = (plen > 3) ? prev[3] : (seq_t)0;
    seq_t res;
    if (A091744_is_fixed_width())
        res = v * A091744_inv9();
    else
        res = v / 9;
    mem_free(prev);
    mem_free(cur);
    return res;
}
