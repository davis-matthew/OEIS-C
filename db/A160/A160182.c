/*
 * A160182  Triangle read by rows, 1 / ((-1)*A129184 * A051731 + I), I =
 *          Identity matrix.
 * https://oeis.org/A160182
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T = (I - S*D)^(-1), where S = A129184 (ones on the subdiagonal)
 *            and D = A051731 (D(n,k)=1 if k|n). So T(k,k) = 1 and, for n > k,
 *            T(n,k) = Sum_{j=k..n-1, j | (n-1)} T(j,k). The triangle is read
 *            by rows
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;

    seq_t *T = mem_new(seq_t, (size_t)r + 2);
    T[k] = 1;
    for (idx_t m = k + 1; m <= r; m++) {
        seq_t s = 0;
        for (idx_t j = k; j < m; j++) {
            if ((m - 1) % j == 0) s += T[j];
        }
        T[m] = s;
    }
    seq_t res = T[r];
    mem_free(T);
    return res;
}
