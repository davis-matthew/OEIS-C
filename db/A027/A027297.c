/*
 * A027297  a(n) = Sum_{k=0..floor((n-3)/2)} T(n,k) * T(n,k+3), with T given
 *          by A026022.
 * https://oeis.org/A027297
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor((n-3)/2)} T(n,k)*T(n,k+3), T = A026022
 *            triangle (row built by its recurrence: T(3,k)=C(3,k);
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 1<=k<=floor((n+2)/2),
 *            T(n,(n+3)/2)=T(n-1,(n+1)/2) for odd n)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 3) return 0;
    size_t sz = (size_t)n + 8;
    seq_t *row = mem_new(seq_t, sz);
    row[0] = 1; row[1] = 3; row[2] = 3; row[3] = 1;
    for (idx_t r = 4; r <= n; ++r) {
        idx_t top = (r + 2) / 2;
        if (r & 1) {
            row[(r + 3) / 2] = row[(r + 1) / 2];
        }
        for (idx_t k = top; k >= 1; --k) {
            row[k] = row[k] + row[k - 1];
        }
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= (n - 3) / 2; ++k) {
        sum += row[k] * row[k + 3];
    }
    mem_free(row);
    return sum;
}
