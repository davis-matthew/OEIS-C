/*
 * A136266  Expansion of B(x, n) = x*B(x, A004001(n - 1)) + B(x, n - A004001(n
 *          - 1)), irregular table read by rows.
 * https://oeis.org/A136266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned, less, tabf
 * Formula:   B(x,0) = 1, B(x,1) = x, B(x,m) = x*B(x,A004001(m-1)) +
 *            B(x,m-A004001(m-1)) for m >= 2. Row r of the table lists the
 *            coefficients of B(x,r-1), lowest power first
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t **rows_p = NULL;
static idx_t *rows_len = NULL;
static idx_t *rows_start = NULL;
static idx_t *hc = NULL;
static idx_t rows_cnt = 0, rows_cap = 0;
static idx_t total_terms = 0;

static void add_row(void) {
  idx_t m = rows_cnt;
  if (m >= rows_cap) {
    idx_t nc = rows_cap ? rows_cap * 2 : 64;
    rows_p = (seq_t **)realloc(rows_p, nc * sizeof(seq_t *));
    rows_len = (idx_t *)realloc(rows_len, nc * sizeof(idx_t));
    rows_start = (idx_t *)realloc(rows_start, nc * sizeof(idx_t));
    hc = (idx_t *)realloc(hc, (nc + 1) * sizeof(idx_t));
    rows_cap = nc;
  }
  /* Hofstadter-Conway $10000 values */
  if (m == 0) hc[0] = 0;
  else if (m <= 2) hc[m] = 1;
  else hc[m] = hc[hc[m - 1]] + hc[m - hc[m - 1]];

  idx_t len;
  seq_t *poly;
  if (m == 0) {
    len = 1;
    poly = mem_new(seq_t, len);
    poly[0] = 1;
  } else if (m == 1) {
    len = 2;
    poly = mem_new(seq_t, len);
    poly[1] = 1;
  } else {
    idx_t p = hc[m - 1], q = m - p;
    idx_t lp = rows_len[p] + 1, lq = rows_len[q];
    len = lp > lq ? lp : lq;
    poly = mem_new(seq_t, len);
    for (idx_t i = 0; i < rows_len[p]; i++) poly[i + 1] = poly[i + 1] + rows_p[p][i];
    for (idx_t i = 0; i < lq; i++) poly[i] = poly[i] + rows_p[q][i];
  }
  rows_p[m] = poly;
  rows_len[m] = len;
  rows_start[m] = total_terms + 1;
  total_terms += len;
  rows_cnt++;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  while (total_terms < n) add_row();
  idx_t lo = 0, hi = rows_cnt - 1;
  while (lo < hi) {
    idx_t mid = lo + (hi - lo + 1) / 2;
    if (rows_start[mid] <= n) lo = mid;
    else hi = mid - 1;
  }
  return rows_p[lo][n - rows_start[lo]];
}
