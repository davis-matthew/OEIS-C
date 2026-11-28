/*
 * A026096  Sum{T(n,k)}, k = 0,1,...,n, where T is the array defined in
 *          A026082.
 * https://oeis.org/A026096
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n+1} T(n+1,k), T = irregular array of A026082
 *            (row 4 = 1,1,4,3,6,3,4,1,1;
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for n>=5, 2<=k<=2n-2;
 *            T(n,0)=1, T(n,1)=n-3). Computed by row-by-row DP
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static seq_t A026096_sum(idx_t r)
{
    seq_t *prev = NULL;
    seq_t result = 0;
    for (idx_t i = 0; i <= r; ++i) {
        idx_t len = (i <= 3) ? (i + 1) : (2 * i + 1);
        seq_t *cur = mem_new(seq_t, (size_t)len);
        if (i == 0) {
            cur[0] = 1;
        } else if (i == 1) {
            cur[0] = 1; cur[1] = 1;
        } else if (i == 2) {
            cur[0] = 1; cur[1] = 2; cur[2] = 1;
        } else if (i == 3) {
            cur[0] = 1; cur[1] = 3; cur[2] = 3; cur[3] = 1;
        } else if (i == 4) {
            static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
            for (idx_t k = 0; k < 9; ++k) cur[k] = (seq_t)row4[k];
        } else {
            for (idx_t k = 0; k < len; ++k) {
                if (k == 0 || k == len - 1) cur[k] = 1;
                else if (k == 1 || k == len - 2) cur[k] = (seq_t)(i - 3);
                else cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
            }
        }
        if (i == r) {
            for (idx_t k = 0; k <= r; ++k) result += cur[k];
        }
        if (prev) mem_free(prev);
        prev = cur;
    }
    if (prev) mem_free(prev);
    return result;
}

seq_t a(idx_t n)
{
    return A026096_sum(n + 1);
}
