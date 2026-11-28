/*
 * A198293  a(n) = (1/n)*A205406(n).
 * https://oeis.org/A198293
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A205406(n)/n, where A205406(n) = s(k)-s(j) for the least
 *            pair (k,j) with n | s(k)-s(j), s(x)=floor((x+1)^2/4); found by a
 *            residue-collision scan
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static idx_t A205406_diff(idx_t n)
{
    bool *seen = (bool *)malloc((size_t)n * sizeof(bool));
    if (!seen) abort();
    idx_t *first_s = (idx_t *)malloc((size_t)n * sizeof(idx_t));
    if (!first_s) { free(seen); abort(); }
    memset(seen, 0, (size_t)n * sizeof(bool));

    idx_t result = 0;
    for (idx_t k = 1; k <= n + 1; ++k) {
        idx_t kj = k + 1;
        idx_t s_k = (kj * kj) / 4;
        idx_t res = s_k % n;
        if (!seen[res]) {
            seen[res] = true;
            first_s[res] = s_k;
        } else {
            result = s_k - first_s[res];
            break;
        }
    }
    free(seen);
    free(first_s);
    return result;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    return (seq_t)(A205406_diff(n) / n);
}
