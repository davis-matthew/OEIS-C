/*
 * A047141  Sum{T(i,n-i): i=0,1,...,n}, array T as in A047140.
 * https://oeis.org/A047141
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), where T(h,k) = number of up/right
 *            lattice paths from (0,0) to (h,k) with no up-step crossing
 *            y=4x/3 (A047140); T(h,k) = T(h-1,k) + [up-step allowed at
 *            x=h]*T(h,k-1), T(0,0)=1
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static bool A047141_up_allowed(idx_t h, idx_t y)
{
    idx_t f = (4 * h) / 3;
    idx_t s = (4 * h + 2) / 3;
    if (f == s) return true;
    return !(y == f && y + 1 == s);
}

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 1;
    seq_t *col = mem_new(seq_t, len);
    seq_t result = 0;
    col[0] = 1;
    for (idx_t h = 0; h <= n; ++h) {
        idx_t kmax = n - h;
        for (idx_t k = 1; k <= kmax; ++k) {
            if (A047141_up_allowed(h, k - 1))
                col[k] += col[k - 1];
        }
        result += col[kmax];
    }
    mem_free(col);
    return result;
}
