/*
 * A105618  Row sums of triangle A105615.
 * https://oeis.org/A105618
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k), where T is A105615: T(n,n) = 1,
 *            T(n,k) = 2*(k+1)*T(n,k+1) + Sum_{j=1..n-k-1} T(j,0)*T(n,j+k+1)
 *            for 0 <= k < n. So a(0) = 1, a(1) = 3
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *col0 = NULL;
    static seq_t *sums = NULL;
    static idx_t computed = 0;

    if (n >= computed) {
        idx_t cap = n + 1;
        col0 = mem_resize(seq_t, col0, cap);
        sums = mem_resize(seq_t, sums, cap);
        for (idx_t r = computed; r <= n; ++r) {
            seq_t *row = mem_new(seq_t, r + 1);
            row[r] = 1;
            seq_t total = 1;
            for (idx_t kk = r; kk > 0; --kk) {
                idx_t k = kk - 1;
                seq_t s = 0;
                for (idx_t j = 1; j + k + 1 <= r; ++j) {
                    s += col0[j] * row[j + k + 1];
                }
                row[k] = (seq_t)(2 * (k + 1)) * row[k + 1] + s;
                total += row[k];
            }
            col0[r] = row[0];
            sums[r] = total;
            mem_free(row);
        }
        computed = n + 1;
    }
    return sums[n];
}
