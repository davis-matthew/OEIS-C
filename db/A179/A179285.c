/*
 * A179285  Triangle T(n,k) read by rows, defined by: T(1,1)=1; n > 1 and k=1:
 *          T(n,1) = T(n-1,2) + T(n,2); k=2: T(n,2) = A000196(n-1); k > 2:
 *          T(n,k) = (Sum_{i=1..k-1} T(n-i,k-1)) - (Sum_{i=1..k-1} T(n-i,k)).
 * https://oeis.org/A179285
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(1,1)=1; T(n,2)=A000196(n-1) for n>=2; T(n,1)=T(n-1,2)+T(n,2)
 *            for n>1; T(n,k)=Sum_{i=1..k-1} T(n-i,k-1) - Sum_{i=1..k-1}
 *            T(n-i,k) for k>2 (zero outside 1<=k<=n); a(n) is the triangle
 *            read by rows
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A179285_tbl = 0;
static size_t A179285_rows = 0;

static seq_t A179285_get(size_t n, size_t k)
{
    if (n < 1 || k < 1 || k > n) return (seq_t)0;
    return A179285_tbl[n * (n - 1) / 2 + k - 1];
}

static void A179285_build(size_t R)
{
    if (A179285_tbl) mem_free(A179285_tbl);
    A179285_tbl = mem_new(seq_t, R * (R + 1) / 2 + 1);
    A179285_rows = R;
    for (size_t n = 1; n <= R; n++) {
        size_t base = n * (n - 1) / 2;
        if (n == 1) {
            A179285_tbl[0] = (seq_t)1;
            continue;
        }
        size_t s = 0;
        while ((s + 1) * (s + 1) <= n - 1) s++;
        A179285_tbl[base + 1] = (seq_t)s;
        A179285_tbl[base + 0] = A179285_get(n - 1, 2) + A179285_tbl[base + 1];
        for (size_t k = 3; k <= n; k++) {
            seq_t sa = 0, sb = 0;
            for (size_t i = 1; i <= k - 1 && i < n; i++) {
                sa += A179285_get(n - i, k - 1);
                sb += A179285_get(n - i, k);
            }
            A179285_tbl[base + k - 1] = sa - sb;
        }
    }
}

seq_t a(idx_t n)
{
    size_t r = 0;
    while ((uint64_t)r * (r + 1) / 2 < (uint64_t)n) r++;
    size_t k = (size_t)((uint64_t)n - (uint64_t)r * (r - 1) / 2);
    if (r > A179285_rows) {
        size_t R = r + 16;
        if (R < 2 * A179285_rows) R = 2 * A179285_rows;
        A179285_build(R);
    }
    return A179285_get(r, k);
}
