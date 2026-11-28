/*
 * A283468  a(n) = A004001(A004001(n-1)) - A004001(n-A004001(n-1)), a(1) =
 *          a(2) = 1.
 * https://oeis.org/A283468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A004001(A004001(n-1)) - A004001(n - A004001(n-1)) for n >
 *            2, a(1) = a(2) = 1; A004001(n) = A004001(A004001(n-1)) +
 *            A004001(n-A004001(n-1)), A004001(1) = A004001(2) = 1
 * Range:     i8 n <= 249, i16 n <= 16384, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *H_cache = NULL;
static idx_t H_len = 0;

static void H_build(idx_t n) {
  if (n < H_len) return;
  idx_t new_len = n + 3;
  seq_t *nc = mem_new(seq_t, new_len);
  idx_t start = 3;
  if (H_cache) {
    for (idx_t i = 0; i < H_len; i++) nc[i] = H_cache[i];
    mem_free(H_cache);
    start = H_len;
  }
  H_cache = nc;
  H_cache[1] = 1;
  H_cache[2] = 1;
  if (start < 3) start = 3;
  for (idx_t i = start; i < new_len; i++) {
    idx_t p = (idx_t)(long long)H_cache[i - 1];
    H_cache[i] = H_cache[p] + H_cache[i - p];
  }
  H_len = new_len;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (n <= 2) return 1;
  H_build(n);
  idx_t p = (idx_t)(long long)H_cache[n - 1];
  return H_cache[p] - H_cache[n - p];
}
