/*
 * A161161  Irregular triangle of differences T(n,k) = A083906(n,k) -
 *          A083906(n-1,k) of q-Binomial coefficients.
 * https://oeis.org/A161161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabf
 * Formula:   T(n,k) = A083906(n,k) - A083906(n-1,k), row n has floor(n^2/4)+1
 *            entries (n>=1), where A083906(n,k) = 2*A083906(n-1,k) -
 *            A083906(n-2,k) + A083906(n-2,k-n+1), A083906(0,0)=1,
 *            A083906(1,0)=2
 * Range:     u8 n <= 235, u16 n <= 1022, u32 n <= 2390, u64 n <= 2390,
 *            u128 n <= 2390, big any n
 * Validated: full, pass, 2390 terms through n = 2390 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static idx_t A161161_rowlen(idx_t m) { return m * m / 4 + 1; }

seq_t a(idx_t n)
{
    idx_t idx = n - 1;
    idx_t r = 1;
    while (idx >= A161161_rowlen(r)) {
        idx -= A161161_rowlen(r);
        r++;
    }
    size_t cap = (size_t)A161161_rowlen(r) + 1;
    seq_t *p0 = mem_new(seq_t, cap);
    seq_t *p1 = mem_new(seq_t, cap);
    seq_t *p2 = mem_new(seq_t, cap);
    size_t l0 = 1, l1 = 1;
    p0[0] = 1;
    p1[0] = 2;
    for (idx_t m = 2; m <= r; m++) {
        size_t L = (size_t)A161161_rowlen(m);
        for (size_t k = 0; k < L; k++) {
            seq_t a1 = 0, a2 = 0, a3 = 0;
            if (k < l1) a1 = p1[k];
            if (k < l0) a2 = p0[k];
            if ((idx_t)k + 1 >= m) {
                size_t j = k - (size_t)(m - 1);
                if (j < l0) a3 = p0[j];
            }
            seq_t t = a1 + a1;
            t += a3;
            p2[k] = t - a2;
        }
        seq_t *tmp = p0;
        p0 = p1;
        p1 = p2;
        p2 = tmp;
        l0 = l1;
        l1 = L;
    }
    seq_t res = p1[(size_t)idx];
    if ((size_t)idx < l0) res -= p0[(size_t)idx];
    mem_free(p0);
    mem_free(p1);
    mem_free(p2);
    return res;
}
