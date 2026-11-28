/*
 * A163313  Triangle read by rows, A010766 convolved with A014668
 *          (diagonalized as an infinite lower triangular matrix).
 * https://oeis.org/A163313
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = floor(n/k) * A014668(k), 1 <= k <= n, read by rows
 *            (A010766 * diag(A014668)); A014668: a(1)=1, a(m)=Sum_{i=1..m-1}
 *            floor((m-1)/i)*a(i)
 * Range:     u8 n <= 44, u16 n <= 152, u32 n <= 560, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t r = 1;
    idx_t start = 1; /* index of first term in row r */
    while (start + r <= n) {
        start += r;
        r++;
    }
    idx_t c = n - start + 1;

    seq_t *e = mem_new(seq_t, (size_t)c + 2);
    e[1] = (seq_t)1;
    for (idx_t k = 2; k <= c; ++k) {
        seq_t total = 0;
        idx_t m = k - 1;
        for (idx_t i = 1; i <= m; ++i) {
            total += (seq_t)(m / i) * e[i];
        }
        e[k] = total;
    }
    seq_t result = (seq_t)(r / c) * e[c];
    mem_free(e);
    return result;
}
