/*
 * A120472  A004001[n + 1]*Fibonacci[n + 1] - 2*A004001[n]*Fibonacci[n] +
 *          A004001[n - 1]*Fibonacci[n - 1].
 * https://oeis.org/A120472
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = h(n+2)*F(n+2) - 2*h(n+1)*F(n+1) + h(n)*F(n), where h =
 *            A004001 (h(0)=0, h(1)=h(2)=1, h(k)=h(h(k-1))+h(k-h(k-1))) and F
 *            = Fibonacci
 * Range:     i8 n <= 8, i16 n <= 19, i32 n <= 29, i64 n <= 29, i128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A004001_cache = NULL;
static idx_t A004001_len = 0;

static seq_t A004001_a(idx_t n) {
  if (n < 1) return 0;
  if (n >= A004001_len) {
    idx_t new_len = n + 3;
    seq_t *nc = mem_new(seq_t, new_len);
    if (A004001_cache) {
      for (idx_t i = 0; i < A004001_len; i++) nc[i] = A004001_cache[i];
      mem_free(A004001_cache);
    }
    A004001_cache = nc;
    A004001_cache[1] = 1;
    A004001_cache[2] = 1;
    for (idx_t i = 3; i < new_len; i++) {
      idx_t p = (idx_t)A004001_cache[i - 1];
      A004001_cache[i] = A004001_cache[p] + A004001_cache[i - p];
    }
    A004001_len = new_len;
  }
  return A004001_cache[n];
}

seq_t a(idx_t n) {
  /* Fibonacci F(n), F(n+1), F(n+2) */
  seq_t f0 = 0, f1 = 1;
  for (idx_t i = 0; i < n; i++) {
    seq_t t = f0 + f1;
    f0 = f1;
    f1 = t;
  }
  seq_t f2 = f0 + f1;
  seq_t r = A004001_a(n + 2) * f2 - 2 * A004001_a(n + 1) * f1 + A004001_a(n) * f0;
  return r;
}
