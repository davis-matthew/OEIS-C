/*
 * A166344  Triangle T(n, k) = coefficients of ( t(n, x) ) where t(n, x) =
 *          (1-x)^(n+1)*p(n, x)/x, p(n, x) = x*D( p(n-1, x) ), with p(1, x) =
 *          x/(1-x)^2, p(2, x) = x*(1+x)/(1-x)^3, and p(3, x) =
 *          x*(1+6*x+x^2)/(1-x)^4, read by rows.
 * https://oeis.org/A166344
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row r>=3: T(r,k) = [x^(k-1)] (4*A_r(x) - (1-x)^2*A_(r-2)(x))/3,
 *            A_m = Eulerian polynomial (sum_{j>=1} j^m x^j =
 *            x*A_m(x)/(1-x)^(m+1)); T(1,1)=1, T(2,k)=1
 * Range:     u8 n <= 17, u16 n <= 39, u32 n <= 96, u64 n <= 220,
 *            u128 n <= 609, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - (r - 1) * r / 2;   /* 1..r */
    if (r <= 2) return (seq_t)1;

    seq_t *x0 = mem_new(seq_t, (size_t)r + 3);
    seq_t *x1 = mem_new(seq_t, (size_t)r + 3);
    seq_t *x2 = mem_new(seq_t, (size_t)r + 3);
    seq_t *p2 = x0, *p1 = x1, *cur = x2;

    for (idx_t m = 1; m <= r; m++) {
        if (m == 1) {
            cur[0] = 1;
        } else {
            for (idx_t i = 0; i < m; i++) {
                seq_t v = 0;
                if (i < m - 1) v += (seq_t)(i + 1) * p1[i];
                if (i >= 1) v += (seq_t)(m - i) * p1[i - 1];
                cur[i] = v;
            }
        }
        seq_t *t = p2;
        p2 = p1;
        p1 = cur;
        cur = t;
    }
    /* p1 = Eulerian row r, cur = Eulerian row r-2 */
    seq_t *e = p1;
    seq_t *f = cur;
    idx_t i = k - 1;
    idx_t fl = r - 2; /* f has indices 0..r-3 */
    seq_t fi = (i < fl) ? f[i] : (seq_t)0;
    seq_t fi1 = (i >= 1 && i - 1 < fl) ? f[i - 1] : (seq_t)0;
    seq_t fi2 = (i >= 2 && i - 2 < fl) ? f[i - 2] : (seq_t)0;
    seq_t d = e[i] + 2 * fi1 - fi - fi2;
    seq_t res = e[i] + d / 3;

    mem_free(x0);
    mem_free(x1);
    mem_free(x2);
    return res;
}
