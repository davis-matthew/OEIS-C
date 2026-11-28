/*
 * A393835  Lexicographically earliest sequence of distinct nonnegative
 *          integers such that for any n >= 0, A393834(n, a(n)) = 1.
 * https://oeis.org/A393835
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least unused m with A393834(n,m) = 1, taken in order n =
 *            0, 1, 2, ... (greedy search). A393834(i,j) = 0 iff the number of
 *            base-3 positions where i and j both have digit 1 is odd. Results
 *            are cached in static state
 * Range:     u8 n <= 242, u16 n <= 6560, u32 n <= 6560, u64 n <= 6560,
 *            u128 n <= 6560, big any n
 * Validated: full, pass, 6561 terms through n = 6560 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static int A393835_cell(idx_t i, idx_t j)
{
    int parity = 0;
    while (i || j) {
        if (i % 3 == 1 && j % 3 == 1) parity ^= 1;
        i /= 3;
        j /= 3;
    }
    return parity ? 0 : 1;
}

static idx_t *A393835_res = NULL;
static unsigned char *A393835_used = NULL;
static idx_t A393835_cap = 0;
static idx_t A393835_done = 0;
static idx_t A393835_lo = 0;

seq_t a(idx_t n)
{
    if (n >= A393835_done) {
        idx_t B = 1;
        while (B <= n) B *= 3;
        if (B > A393835_cap) {
            idx_t *nr = (idx_t *)realloc(A393835_res, (size_t)B * sizeof(idx_t));
            unsigned char *nu = (unsigned char *)realloc(A393835_used, (size_t)B);
            A393835_res = nr;
            A393835_used = nu;
            memset(A393835_used + A393835_cap, 0, (size_t)(B - A393835_cap));
            A393835_cap = B;
        }
        for (idx_t k = A393835_done; k < B; k++) {
            if (A393835_used[k]) {
                /* already assigned as partner of earlier index (self-inverse) */
            }
            idx_t m = A393835_lo;
            while (A393835_used[m] || !A393835_cell(k, m)) m++;
            A393835_res[k] = m;
            A393835_used[m] = 1;
            while (A393835_lo < A393835_cap && A393835_used[A393835_lo]) A393835_lo++;
        }
        A393835_done = B;
    }
    return (seq_t)A393835_res[n];
}
