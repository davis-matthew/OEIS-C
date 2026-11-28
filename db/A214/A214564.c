/*
 * A214564  Number T(n,k) of totally symmetric plane partitions with largest
 *          part <= n and exactly k orbits under action of the symmetric group
 *          S_3; triangle T(n,k), n>=0, 0<=k<=A000292(n), read by rows.
 * https://oeis.org/A214564
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row m g.f. = Product_{1<=i<=j<=k<=m}
 *            (1-q^(i+j+k-1))/(1-q^(i+j+k-2)); a(n) is the flattened triangle,
 *            computed by power-series multiply/divide
 * Range:     u8 n <= 157, u16 n <= 410, u32 n <= 1531, u64 n <= 5298,
 *            u128 n <= 10647, big any n
 * Validated: full, pass, 10648 terms through n = 10647 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A214564_row = 0;
static idx_t A214564_row_m = (idx_t)-1;
static idx_t A214564_row_len = 0;

static void A214564_build(idx_t m)
{
    idx_t D = m * (m + 1) * (m + 2) / 6;
    idx_t i, j, k, t;
    seq_t *c;
    if (A214564_row) { mem_free(A214564_row); A214564_row = 0; }
    c = mem_new(seq_t, (size_t)D + 1);
    c[0] = 1;
    for (i = 1; i <= m; i++)
        for (j = i; j <= m; j++)
            for (k = j; k <= m; k++) {
                idx_t a = i + j + k - 1;
                idx_t b = a - 1;
                for (t = b; t <= D; t++) c[(size_t)t] += c[(size_t)(t - b)];
                for (t = D; t >= a; t--) c[(size_t)t] -= c[(size_t)(t - a)];
            }
    A214564_row = c;
    A214564_row_m = m;
    A214564_row_len = D + 1;
}

seq_t a(idx_t n)
{
    idx_t m = 0;
    for (;;) {
        idx_t len = m * (m + 1) * (m + 2) / 6 + 1;
        if (n < len) break;
        n -= len;
        m++;
    }
    if (A214564_row_m != m) A214564_build(m);
    return A214564_row[(size_t)n];
}
