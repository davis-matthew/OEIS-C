/*
 * A189213  Positions of 0 in A189212; complement of A189214.
 * https://oeis.org/A189213
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189212, where A189212 is built
 *            by a(1)=0, a(2k^2-k)=a(k), a(v(k))=1-a(k), v(k) = smallest
 *            unassigned index > k. Computed by simulating the construction on
 *            a growing prefix
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static bool A189213_build(idx_t L, idx_t n, idx_t *out)
{
    unsigned char *val = (unsigned char *)malloc((size_t)(L + 2));
    unsigned char *vis = (unsigned char *)malloc((size_t)(L + 2));
    if (!val || !vis) {
        free(val);
        free(vis);
        return false;
    }
    for (idx_t i = 0; i <= L + 1; ++i) { val[i] = 0; vis[i] = 0; }
    val[1] = 0;
    vis[1] = 1;
    idx_t count = 0;
    bool found = false;
    for (idx_t k = 1; k <= L; ++k) {
        unsigned char ak = val[k];
        if (!ak) {
            ++count;
            if (count == n) { *out = k; found = true; break; }
        }
        idx_t h = 2 * k * k - k;
        if (h <= L) {
            val[h] = ak;
            vis[h] = 1;
        }
        idx_t j = k + 1;
        while (j <= L && vis[j]) ++j;
        if (j <= L) {
            val[j] = (unsigned char)(ak ? 0 : 1);
            vis[j] = 1;
        }
    }
    free(val);
    free(vis);
    return found;
}

seq_t a(idx_t n)
{
    idx_t L = 2 * n + 16;
    idx_t pos = 0;
    for (;;) {
        if (A189213_build(L, n, &pos)) return (seq_t)pos;
        L *= 2;
    }
}
