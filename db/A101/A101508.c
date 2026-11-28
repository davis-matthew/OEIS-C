/*
 * A101508  Product of binomial matrix and the Mobius matrix A051731.
 * https://oeis.org/A101508
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = Sum_{i=0..n, (k+1) | (i+1)} C(n,i) (Pascal's triangle by additions)
 * Range:     u8 n <= 35, u16 n <= 135, u32 n <= 527, u64 n <= 2079,
 *            u128 n <= 8255, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t *row = NULL;
static uint64_t rown = (uint64_t)-1, rcap = 0;

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 0;
    while ((n + 1) * (n + 2) / 2 <= N) n++;
    uint64_t k = N - n * (n + 1) / 2;
    if (rown == (uint64_t)-1 || n < rown) {
        if (rcap < n + 2) { mem_free(row); rcap = 2 * (n + 2); row = mem_new(seq_t, rcap); }
        row[0] = 1; rown = 0;
    }
    if (rcap < n + 2) {
        uint64_t nc = 2 * (n + 2);
        row = mem_resize(seq_t, row, nc);
        for (uint64_t i = rcap; i < nc; i++) row[i] = 0;
        rcap = nc;
    }
    while (rown < n) {                         /* row n of Pascal's triangle */
        rown++;
        row[rown] = 1;
        for (uint64_t j = rown - 1; j >= 1; j--) row[j] += row[j - 1];
    }
    seq_t s = 0;
    for (uint64_t i = k; i <= n; i += k + 1) s += row[i];   /* i+1 == 0 (mod k+1) */
    return s;
}
