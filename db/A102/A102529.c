/*
 * A102529  Complement of A102528.
 * https://oeis.org/A102529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A102528(n+1) + floor((n+1)/2), where A102528(k) is the
 *            least positive integer not equal to A102528(j) or
 *            A102528(j)+floor(j/2) for any j<k (greedy sieve)
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    idx_t size = 3 * m + 16;
    unsigned char *used = (unsigned char *)calloc((size_t)size, 1);
    if (!used) exit(EXIT_FAILURE);
    idx_t cand = 1;
    idx_t last = 0;
    for (idx_t k = 1; k <= m; k++) {
        while (used[cand]) cand++;
        last = cand;
        used[cand] = 1;
        used[cand + k / 2] = 1;
    }
    free(used);
    return (seq_t)last + (seq_t)(m / 2);
}
