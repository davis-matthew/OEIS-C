/*
 * A168443  Triangle, T(n,k) = number of compositions a(1),...,a(k) of n, such
 *          that a(i+1) <= a(i) + 1 for 1 <= i < k.
 * https://oeis.org/A168443
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) is the nth element of the triangle of restricted
 *            compositions (OEIS A168443), read row‑wise. The triangle entry
 *            T(n,k) counts compositions of n into k parts a(1)…a(k) with
 *            a(i+1) ≤ a(i)+1
 * Range:     u8 n <= 97, u16 n <= 289, u32 n <= 1014, u64 n <= 3703,
 *            u128 n <= 13957, big any n
 * Validated: full, pass, 20100 terms through n = 20100 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Dynamic programming over the last part.  f(m,k,last) counts the
   compositions of m into k parts ending in `last`; a part may follow the
   previous one only if it is at most one larger, so
       f(m,k,last) = sum over prev >= last-1 of f(m-last, k-1, prev).
   The table keeps the suffix sums G(m,k,x) = sum over prev >= x of f(m,k,prev),
   which makes each entry one lookup, and T(m,k) = G(m,k,1).  It is built for
   as many rows as needed and rebuilt larger (by a quarter) when a later
   call needs more; a fixed 150 rows returned 0 from row 151, n = 11326. */
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *G = NULL;        /* G(m,k,x) for 0 <= m,k <= cap, 0 <= x <= cap+1 */
static idx_t cap = 0;

#define GI(m, k, x) G[(((size_t)(m) * (size_t)(cap + 1)) + (size_t)(k)) * (size_t)(cap + 2) + (size_t)(x)]

static void build(idx_t rows)
{
    if (G != NULL && rows <= cap) return;
    idx_t new_cap = cap + cap / 4;
    if (new_cap < rows) new_cap = rows;
    if (new_cap < 16) new_cap = 16;
    mem_free(G);
    cap = new_cap;
    G = mem_new(seq_t, (size_t)(cap + 1) * (size_t)(cap + 1) * (size_t)(cap + 2));   /* zeroed */
    if (!G) abort();

    for (idx_t m = 1; m <= cap; ++m) {
        for (idx_t k = 1; k <= m; ++k) {
            /* x runs down so G(m,k,x+1) is ready; f is 0 for x > m-(k-1) */
            for (idx_t x = m; ; --x) {
                seq_t f = 0;
                if (x >= 1 && x <= m - (k - 1)) {
                    if (k == 1)
                        f = (x == m) ? (seq_t)1 : (seq_t)0;
                    else
                        f = GI(m - x, k - 1, x - 1);
                }
                GI(m, k, x) = f + GI(m, k, x + 1);
                if (x == 0) break;
            }
        }
    }
}

seq_t a(idx_t n)
{
    /* Locate (row,column) that corresponds to index n in row-wise order. */
    idx_t r = 1;
    idx_t cum = 0;
    while (cum + r < n) {
        cum += r;
        ++r;
    }
    idx_t c = n - cum;   /* 1 <= c <= r */

    build(r);
    return GI(r, c, 1);
}
