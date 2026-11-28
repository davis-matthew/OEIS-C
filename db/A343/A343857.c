/*
 * A343857  Partial sums of A343856.
 * https://oeis.org/A343857
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A343856(k), a(0) = 0, where A343856 is read
 *            by rows R_1 = [1] and R_(m+1) obtained from R_m by replacing
 *            each consecutive pair (x, y) with x, x, 2*y (a final unpaired x
 *            becomes x, x). Row m has A061419(m) terms summing to 2^(m-1)
 * Range:     u8 n <= 76, u16 n <= 2120, u32 n <= 10776, u64 n <= 10776,
 *            u128 n <= 10776, big any n
 * Validated: full, pass, 10777 terms through n = 10776 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A343857_rows = NULL;  /* longest row built so far (each row is a prefix of the next) */
static idx_t A343857_len = 0;

static void A343857_extend(idx_t need)
{
    if (A343857_len == 0) {
        A343857_rows = mem_new(seq_t, 1);
        if (!A343857_rows) abort();
        A343857_rows[0] = (seq_t)1;
        A343857_len = 1;
    }
    while (A343857_len < need) {
        idx_t size = A343857_len;
        idx_t nsize = size + (size + 1) / 2;
        seq_t *nxt = mem_new(seq_t, nsize);
        if (!nxt) abort();
        idx_t o = 0;
        idx_t i = 0;
        for (; i + 1 < size; i += 2) {
            nxt[o++] = A343857_rows[i];
            nxt[o++] = A343857_rows[i];
            nxt[o++] = A343857_rows[i + 1] * 2;
        }
        if (i < size) {
            nxt[o++] = A343857_rows[i];
            nxt[o++] = A343857_rows[i];
        }
        mem_free(A343857_rows);
        A343857_rows = nxt;
        A343857_len = nsize;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* Flattened sequence: rows R_1, R_2, ...; row m has length L_m. */
    idx_t remaining = n;
    idx_t L = 1;
    seq_t total = (seq_t)0;
    seq_t rowsum = (seq_t)1;
    /* Skip whole rows: sum of row m is 2^(m-1). */
    while (remaining >= L) {
        total += rowsum;
        remaining -= L;
        if (remaining == 0) return total;
        rowsum = rowsum * 2;
        L = L + (L + 1) / 2;
    }
    /* Partial row: the first 'remaining' terms (rows are prefixes of later rows). */
    A343857_extend(remaining);
    for (idx_t i = 0; i < remaining; ++i) total += A343857_rows[i];
    return total;
}
