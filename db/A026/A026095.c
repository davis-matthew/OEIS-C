/*
 * A026095  a(n) = Sum{T(k,k-1)}, k = 1,2,...,n, where T is the array defined
 *          in A026082.
 * https://oeis.org/A026095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(k,k-1), T as in A026082 (rows 0..3
 *            binomial; row 4 = 1,1,4,3,6,3,4,1,1; for r>=5 T(r,0)=T(r,2r)=1,
 *            T(r,1)=T(r,2r-1)=r-3, T(r,k)=T(r-1,k-2)+T(r-1,k-1)+T(r-1,k));
 *            a(1)=1,a(2)=3,a(3)=6,a(4)=9
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 23, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)3;
    if (n == 3) return (seq_t)6;
    if (n == 4) return (seq_t)9;

    idx_t cap = 2 * n + 2;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);

    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (int i = 0; i < 9; ++i) prev[i] = (seq_t)row4[i];

    seq_t sum = (seq_t)9;
    for (idx_t r = 5; r <= n; ++r) {
        idx_t len = 2 * r + 1;
        for (idx_t k = 0; k < len; ++k) {
            if (k == 0 || k == len - 1) {
                cur[k] = (seq_t)1;
            } else if (k == 1 || k == len - 2) {
                cur[k] = (seq_t)(r - 3);
            } else {
                cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
            }
        }
        sum += cur[r - 1];
        seq_t *t = prev; prev = cur; cur = t;
    }

    mem_free(prev);
    mem_free(cur);
    return sum;
}
