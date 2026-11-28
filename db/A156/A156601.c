/*
 * A156601  Triangle T(n, k, m) = t(n, m)/(t(k, m)*t(n-k, m)), where t(n, k) =
 *          Product_{j=1..n} p(j, k+1), p(n, x) = Sum_{j=0..n}
 *          (-1)^j*A053122(n, j)*x^j, and m = 7, read by rows.
 * https://oeis.org/A156601
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = Product_{j=1..k} u(n-k+j)/u(j), where u(j) =
 *            p(j,8)/p(1,8) * satisfies u(0) = 0, u(1) = 1, u(j) = -6*u(j-1) -
 *            u(j-2) (Lucas U-sequence, P=-6, Q=1). * Computed by the
 *            Lucas-nomial recurrence * T(n,k) = u(k+1)*T(n-1,k) -
 *            u(n-k-1)*T(n-1,k-1), T(n,0) = T(n,n) = 1; * a(n) is the triangle
 *            read...
 * Range:     i8 n <= 10, i16 n <= 16, i32 n <= 38, i64 n <= 59, i128 n <= 124,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = 0;
    while ((idx_t)((r + 1) * (r + 2) / 2) <= n) ++r;
    size_t c = (size_t)(n - (idx_t)(r * (r + 1) / 2));

    seq_t *u = mem_new(seq_t, r + 3);
    u[0] = 0;
    u[1] = 1;
    for (size_t j = 2; j < r + 3; ++j) u[j] = -6 * u[j - 1] - u[j - 2];

    seq_t *row = mem_new(seq_t, r + 2);
    row[0] = 1;
    for (size_t i = 1; i <= r; ++i) {
        /* update row i-1 into row i, from high k to low k */
        row[i] = 1;
        for (size_t k = i - 1; k >= 1; --k) {
            row[k] = u[k + 1] * row[k] - u[i - k - 1] * row[k - 1];
        }
        row[0] = 1;
    }
    seq_t res = row[c];
    mem_free(row);
    mem_free(u);
    return res;
}
