/*
 * A335601  The number of mixed trees with n nodes and n-2 arcs.
 * https://oeis.org/A335601
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] (B(x)^2 + B(x^2))/2, where B(x) = Sum_{k>=1}
 *            A000151(k) x^k. Computed as Sum_{k<n/2} b(k)b(n-k) + (n even ?
 *            b(n/2)(b(n/2)+1)/2 : 0)
 * Range:     u8 n <= 6, u16 n <= 9, u32 n <= 16, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 27 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/gcd.h"

static int a151_width(void)
{
    seq_t x = 1;
    int w = 0;
    while (x != 0 && w < 400) {
        x *= 2;
        w++;
    }
    return (x == 0) ? w : 0;
}

#define A151_MAXN 10010
#define A151_FIX 300

static seq_t a151_fixed(idx_t n)
{
    seq_t F[A151_FIX];
    seq_t C[A151_FIX];
    idx_t k, t, j, jmax, i;
    for (i = 0; i < n; i++) F[i] = 0;
    F[0] = 1;
    for (k = 1; k + 1 <= n; k++) {
        seq_t m = F[k - 1] * 2;
        jmax = (n - 1) / k;
        C[0] = 1;
        for (j = 1; j <= jmax; j++) {
            seq_t d = (seq_t)j;
            seq_t c = C[j - 1];
            seq_t g = gcd(c, d);
            c /= g;
            c *= (m + (seq_t)(j - 1)) / (d / g);
            C[j] = c;
        }
        for (t = n - 1; t >= k; t--) {
            seq_t s = 0;
            for (j = 1; j * k <= t; j++)
                s += C[j] * F[t - j * k];
            F[t] += s;
        }
    }
    return F[n - 1];
}

static seq_t a151_A[A151_MAXN + 2];
static seq_t a151_C[A151_MAXN + 2];
static idx_t a151_have = 0;

static seq_t a151_rec(idx_t n)
{
    if (n > A151_MAXN) return 0;
    if (a151_have == 0) {
        a151_A[1] = 1;
        a151_C[1] = 2;
        a151_have = 1;
    }
    while (a151_have < n) {
        idx_t m = a151_have, k, d, q;
        seq_t S = 0, c = 0;
        for (k = 1; k <= m; k++)
            S += a151_C[k] * a151_A[m + 1 - k];
        a151_A[m + 1] = S / (seq_t)m;
        q = m + 1;
        for (d = 1; d * d <= q; d++) {
            if (q % d == 0) {
                idx_t e = q / d;
                c += (seq_t)d * 2 * a151_A[d];
                if (e != d) c += (seq_t)e * 2 * a151_A[e];
            }
        }
        a151_C[m + 1] = c;
        a151_have = m + 1;
    }
    return a151_A[n];
}

static seq_t A000151_a(idx_t n)
{
    static int w = -1;
    if (n < 1) return 0;
    if (w < 0) w = a151_width();
    if (w > 0 && n <= (idx_t)(2 * w) && n < A151_FIX)
        return a151_fixed(n);
    return a151_rec(n);
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    if (n < 2) return 0;
    for (k = 1; 2 * k < n; k++)
        s += A000151_a(k) * A000151_a(n - k);
    if (n % 2 == 0) {
        seq_t h = A000151_a(n / 2);
        if (h % 2 == 0)
            s += (h / 2) * (h + 1);
        else
            s += h * ((h + 1) / 2);
    }
    return s;
}
