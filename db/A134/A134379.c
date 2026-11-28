/*
 * A134379  A084938 * A000012.
 * https://oeis.org/A134379
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = R(r,c) = Sum_{j=c..r} T(r,j), where n = r(r+1)/2 + c,
 *            0<=c<=r, and T is A084938: T(0,0)=1, T(n,n)=1, T(n,0)=0 for n>0,
 *            T(n,k) = Sum_{j=0..n-k} j!*T(n-j-1,k-1)
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *g_T = NULL;
static idx_t g_rows = 0;

static void ensure_rows(idx_t r)
{
    if (r < g_rows) return;
    idx_t newrows = r + 1;
    g_T = mem_resize(seq_t, g_T, (newrows * (newrows + 1)) / 2);
    while (g_rows < newrows) {
        idx_t n = g_rows;
        seq_t *row = g_T + (n * (n + 1)) / 2;
        for (idx_t k = 0; k <= n; ++k) row[k] = 0;
        if (n == 0) {
            row[0] = 1;
        } else {
            row[n] = 1;
            for (idx_t k = 1; k < n; ++k) {
                seq_t sum = 0;
                seq_t fact = 1;
                for (idx_t j = 0; j <= n - k; ++j) {
                    if (j > 0) fact *= (seq_t)j;
                    idx_t pr = n - j - 1;
                    sum += fact * g_T[(pr * (pr + 1)) / 2 + (k - 1)];
                }
                row[k] = sum;
            }
        }
        ++g_rows;
    }
}

seq_t a(idx_t n)
{
    idx_t r = 0, cum = 0;
    while (cum + r + 1 <= n) {
        cum += r + 1;
        ++r;
    }
    idx_t c = n - cum;
    ensure_rows(r);
    seq_t *row = g_T + (r * (r + 1)) / 2;
    seq_t s = 0;
    for (idx_t j = c; j <= r; ++j) s += row[j];
    return s;
}
