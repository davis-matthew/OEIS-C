/*
 * A051714  Numerators of table a(n,k) read by antidiagonals: a(0,k) =
 *          1/(k+1), a(n+1,k) = (k+1)*(a(n,k) - a(n,k+1)), n >= 0, k >= 0.
 * https://oeis.org/A051714
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac, nice, easy, tabl, look
 * Formula:   a(0,k) = 1/(k+1), a(n+1,k) = (k+1)(a(n,k) - a(n,k+1)); numerators, read by
 *            antidiagonals s = n + k with n = 0..s (exact rationals)
 * Range:     i8 n <= 83, i16 n <= 145, i32 n <= 340, i64 n <= 693,
 *            i128 n <= 1762, big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-25)
 * Helpers:   bigrat
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bigrat.h"

/* the whole table with n + k <= S is kept (rows r[n][k], k <= S - n) and
   rebuilt for a doubled S when an antidiagonal beyond it is asked for */
static br **tab = NULL;
static uint64_t S = 0;

static void build(uint64_t NS)
{
    if (tab) { for (uint64_t i = 0; i <= S; i++) { for (uint64_t k = 0; k <= S - i; k++) br_free(&tab[i][k]); free(tab[i]); } free(tab); }
    tab = (br **)malloc((NS + 1) * sizeof(br *));
    for (uint64_t i = 0; i <= NS; i++) tab[i] = (br *)calloc(NS - i + 1, sizeof(br));
    for (uint64_t k = 0; k <= NS; k++) br_set_i64(&tab[0][k], 1, k + 1);
    for (uint64_t i = 1; i <= NS; i++)
        for (uint64_t k = 0; k <= NS - i; k++) {
            br_sub(&tab[i][k], &tab[i - 1][k], &tab[i - 1][k + 1]);
            br_mul_i64(&tab[i][k], (int64_t)(k + 1), 1);
        }
    S = NS;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t i = N - s * (s + 1) / 2;            /* row i, column s - i */
    if (!tab || s > S) build(s < 2 * S ? 2 * S : (s < 16 ? 16 : s));
    return br_num_seq(&tab[i][s - i]);
}
