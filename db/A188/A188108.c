/*
 * A188108  Triangle T(n,m) read by rows, obtained from [A(x)]^m = Sum_{n>=m}
 *          T(n,m)*x^n, where A(x) (the g.f. for A069271) satisfies
 *          2*x^2*A(x)^3 = 1 - 2*x*A(x) - sqrt(1-4*x*A(x)).
 * https://oeis.org/A188108
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,m) = (m/n)*A039598(2*n-m-1,n-1), where A039598(r,k) is the
 *            Catalan triangle with rows 1; 2,1; 5,4,1; ...
 *            (T(r,0)=2T(r-1,0)+T(r-1,1),
 *            T(r,k)=T(r-1,k-1)+2T(r-1,k)+T(r-1,k+1)). Triangle read by rows,
 *            a(n(n-1)/2+m)=T(n,m), 1<=m<=n
 * Range:     u8 n <= 10, u16 n <= 21, u32 n <= 66, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static idx_t A188108_gcd(idx_t x, idx_t y)
{
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t idx)
{
    idx_t n = 1;
    while (n * (n + 1) / 2 < idx) ++n;
    idx_t m = idx - n * (n - 1) / 2;
    idx_t r = 2 * n - m - 1;
    idx_t k = n - 1;

    seq_t *prev = mem_new(seq_t, (size_t)(r + 3));
    seq_t *cur = mem_new(seq_t, (size_t)(r + 3));
    prev[0] = 1;
    for (idx_t row = 1; row <= r; ++row) {
        for (idx_t c = 0; c <= row; ++c) {
            seq_t v = prev[c] * 2 + prev[c + 1];
            if (c > 0) v += prev[c - 1];
            cur[c] = v;
        }
        cur[row + 1] = 0;
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t X = prev[k];
    mem_free(prev);
    mem_free(cur);

    idx_t g = A188108_gcd(m, n);
    idx_t d = n / g, f = m / g;
    return (X / (seq_t)d) * (seq_t)f;
}
