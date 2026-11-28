/*
 * A216355  G.f.: A(x) = exp( Sum_{n>=1} A000172(n^2)*x^n/n ) where Franel
 *          number A000172(n) = Sum_{k=0..n} C(n,k)^3.
 * https://oeis.org/A216355
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   n*a(n) = Sum_{k=1..n} A000172(k^2)*a(n-k), a(0) = 1 (from A(x) =
 *            exp(Sum_{n>=1} A000172(n^2)*x^n/n))
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A216355_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static seq_t A216355_franel(idx_t n)
{
    if (A216355_is_fixed_width()) {
        seq_t c = 1, s = 0;
        idx_t k;
        for (k = 0; k <= n; k++) {
            s += c * c * c;
            if (k < n) {
                c = c * (seq_t)(n - k);
                c = c / (seq_t)(k + 1);
            }
        }
        return s;
    } else {
        seq_t prev, cur, next, m;
        idx_t i;
        if (n == 0)
            return (seq_t)1;
        prev = 1;
        cur = 2;
        for (i = 1; i < n; i++) {
            m = (seq_t)i;
            next = ((7 * m * m + 7 * m + 2) * cur + 8 * m * m * prev)
                   / ((m + 1) * (m + 1));
            prev = cur;
            cur = next;
        }
        return cur;
    }
}

seq_t a(idx_t n)
{
    seq_t *b = mem_new(seq_t, (size_t)n + 1);
    seq_t *r = mem_new(seq_t, (size_t)n + 1);
    seq_t res, s;
    idx_t i, k;
    for (k = 1; k <= n; k++)
        b[k] = A216355_franel(k * k);
    r[0] = 1;
    for (i = 1; i <= n; i++) {
        s = 0;
        for (k = 1; k <= i; k++)
            s += b[k] * r[i - k];
        r[i] = s / (seq_t)i;
    }
    res = r[n];
    mem_free(b);
    mem_free(r);
    return res;
}
