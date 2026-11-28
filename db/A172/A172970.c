/*
 * A172970  Triangle T(n, k) = A172452(n) - A172452(k) - A172452(n-k), read by
 *          rows.
 * https://oeis.org/A172970
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = c(n) - c(k) - c(n-k), c(n) = Product_{j=1..n}
 *            A004001(j), c(0)=1; a(m) is T read by rows (n = row, k = 0..n)
 * Range:     i8 n <= 28, i16 n <= 66, i32 n <= 136, i64 n <= 325,
 *            i128 n <= 861, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A004001_cache = NULL;
static idx_t A004001_cache_len = 0;

static seq_t A004001_a(idx_t n) {
  if (n < 1) return 0;
  if (n >= A004001_cache_len) {
    idx_t new_len = (n < 2) ? 3 : n + 1;
    seq_t *new_cache = mem_new(seq_t, new_len);
    if (A004001_cache) {
      for (idx_t i = 0; i < A004001_cache_len; i++) new_cache[i] = A004001_cache[i];
      mem_free(A004001_cache);
    }
    A004001_cache = new_cache;
    if (A004001_cache_len == 0) {
      A004001_cache[1] = 1;
      A004001_cache[2] = 1;
      A004001_cache_len = 3;
    }
    for (idx_t i = A004001_cache_len; i <= n; i++) {
      seq_t a_prev = A004001_cache[i - 1];
      idx_t idx1 = (idx_t)a_prev;
      idx_t idx2 = i - idx1;
      A004001_cache[i] = A004001_cache[idx1] + A004001_cache[idx2];
    }
    A004001_cache_len = new_len;
  }
  return A004001_cache[n];
}

seq_t a(idx_t m) {
  idx_t n = 0;
  while ((n + 1) * (n + 2) / 2 <= m) n++;
  idx_t k = m - n * (n + 1) / 2;
  seq_t *c = mem_new(seq_t, n + 1);
  c[0] = 1;
  for (idx_t j = 1; j <= n; j++) c[j] = c[j - 1] * A004001_a(j);
  seq_t r = c[n] - c[k] - c[n - k];
  mem_free(c);
  return r;
}
