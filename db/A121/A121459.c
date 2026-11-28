/*
 * A121459  Let f(n) = A004001(n)^2 - A005185(n)^2. Then a(n) = f(abs(f(n-1)))
 *          + f(abs(n - f(n-1))).
 * https://oeis.org/A121459
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, less
 * Formula:   f(n) = A004001(n)^2 - A005185(n+1)^2 for n >= 1, f(0) = 0; a(n)
 *            = f(|f(n-1)|) + f(|n - f(n-1)|)
 * Range:     i8 n <= 15, i16 n <= 95, i32 n <= 350, i64 n <= 350,
 *            i128 n <= 350, big any n
 * Validated: full, pass, 350 terms through n = 350 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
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

static seq_t *A005185_memo = NULL;
static idx_t A005185_memo_len = 0;

static seq_t A005185_a(idx_t n) {
  if (n <= 0) return 0;
  if (n <= 2) return 1;
  if (n >= A005185_memo_len) {
    idx_t old_len = A005185_memo_len;
    idx_t new_len = n + 1;
    seq_t *p = mem_new(seq_t, (size_t)new_len);
    if (A005185_memo != NULL) {
      for (idx_t i = 0; i < old_len; i++) p[i] = A005185_memo[i];
      mem_free(A005185_memo);
    }
    A005185_memo = p;
    if (old_len == 0) {
      A005185_memo[1] = 1;
      A005185_memo[2] = 1;
      old_len = 3;
    }
    for (idx_t i = old_len; i <= n; i++) {
      idx_t idx1 = i - (idx_t)A005185_memo[i - 1];
      idx_t idx2 = i - (idx_t)A005185_memo[i - 2];
      A005185_memo[i] = A005185_memo[idx1] + A005185_memo[idx2];
    }
    A005185_memo_len = new_len;
  }
  return A005185_memo[n];
}

static seq_t f_val(idx_t m) {
  if (m == 0) return 0;
  seq_t h = A004001_a(m);
  seq_t q = A005185_a(m + 1);
  return h * h - q * q;
}

seq_t a(idx_t n) {
  seq_t fp = f_val(n - 1);
  seq_t x = fp < 0 ? -fp : fp;
  seq_t y = (seq_t)n - fp;
  if (y < 0) y = -y;
  return f_val((idx_t)x) + f_val((idx_t)y);
}
