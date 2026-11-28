/*
 * A176917  Triangle read by rows, A077049 * the diagonalized version of
 *          A002033.
 * https://oeis.org/A176917
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A002033(k-1) if k divides (n+1), else 0, for 1<=k<=n;
 *            triangle read by rows (A077049 * diag(A002033)). Here
 *            A002033(k-1) = number of ordered factorizations of k, f(1)=1,
 *            f(m) = Sum_{d|m, d<m} f(d)
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   isqrt, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/isqrt.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t r = (isqrt(8 * n - 7) + 1) / 2;
    if (r < 1) r = 1;
    while (r > 1 && r * (r - 1) / 2 >= n) --r;
    while (r * (r + 1) / 2 < n) ++r;
    idx_t k = n - r * (r - 1) / 2;
    if ((r + 1) % k != 0) return (seq_t)0;

    seq_t *f = mem_new(seq_t, (size_t)k + 1);
    f[1] = 1;
    for (idx_t m = 1; m <= k; m++) {
        for (idx_t j = 2 * m; j <= k; j += m) {
            f[j] += f[m];
        }
    }
    seq_t res = f[k];
    mem_free(f);
    return res;
}
