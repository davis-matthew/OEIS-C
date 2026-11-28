/*
 * A346778  Least k >= 1 such that {b(1), b(2), ..., b(k)} = {n, n-1, ...,
 *          n-k+1} and b(k+1) = n-k where b(1..n) is row n of A088643, or k =
 *          0 if no such k >= 1 exists.
 * https://oeis.org/A346778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>=1 with {b(1..k)} = {n,...,n-k+1} and b(k+1) =
 *            n-k, where b is row n of A088643 (built greedily); 0 if none.
 *            Computed by direct simulation
 * Range:     u8 n <= 484, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (N < 2) return (seq_t)0;

    size_t lim = 2 * N + 1;
    unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
    unsigned char *used = (unsigned char *)calloc(N + 1, 1);
    size_t *row = (size_t *)malloc((N + 1) * sizeof(size_t));
    if (!comp || !used || !row) exit(1);

    comp[0] = comp[1] = 1;
    for (size_t i = 2; i * i <= lim; ++i)
        if (!comp[i])
            for (size_t j = i * i; j <= lim; j += i) comp[j] = 1;

    size_t len = 0;
    row[len++] = N;
    size_t prev = N;
    for (;;) {
        size_t cand = 0;
        for (size_t m = N - 1; m >= 1; --m) {
            if (!used[m] && !comp[prev + m]) { cand = m; break; }
        }
        if (cand == 0) break;
        used[cand] = 1;
        row[len++] = cand;
        prev = cand;
    }

    size_t result = 0;
    size_t mn = N;
    for (size_t k = 1; k + 1 <= len; ++k) {
        if (row[k - 1] < mn) mn = row[k - 1];
        if (mn == N - k + 1 && row[k] == N - k) { result = k; break; }
    }

    free(comp);
    free(used);
    free(row);
    return (seq_t)result;
}
