/*
 * A120474  Second differences of A004001.
 * https://oeis.org/A120474
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A004001(n+2) - 2*A004001(n+1) + A004001(n), where
 *            A004001(n) = A004001(A004001(n-1)) + A004001(n-A004001(n-1)),
 *            A004001(1) = A004001(2) = 1
 * Range:     i8 n <= 247, i16 n <= 9998, i32 n <= 9998, i64 n <= 9998,
 *            i128 n <= 9998, big any n
 * Validated: full, pass, 9998 terms through n = 9998 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A120474_cache = NULL;
static idx_t A120474_len = 0; /* highest index filled */
static idx_t A120474_cap = 0;

static void A120474_extend(idx_t n) {
  if (n < 2) n = 2;
  if (n >= A120474_cap) {
    idx_t new_cap = n + 1;
    if (new_cap < 2 * A120474_cap) new_cap = 2 * A120474_cap;
    if (new_cap < 8) new_cap = 8;
    seq_t *nc = mem_new(seq_t, new_cap);
    if (A120474_cache) {
      for (idx_t i = 0; i <= A120474_len; i++) nc[i] = A120474_cache[i];
      mem_free(A120474_cache);
    }
    A120474_cache = nc;
    A120474_cap = new_cap;
  }
  if (A120474_len < 2) {
    A120474_cache[1] = 1;
    A120474_cache[2] = 1;
    A120474_len = 2;
  }
  for (idx_t i = A120474_len + 1; i <= n; i++) {
    idx_t p = (idx_t)A120474_cache[i - 1];
    A120474_cache[i] = A120474_cache[p] + A120474_cache[i - p];
  }
  if (n > A120474_len) A120474_len = n;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  A120474_extend(n + 2);
  return A120474_cache[n + 2] - 2 * A120474_cache[n + 1] + A120474_cache[n];
}
