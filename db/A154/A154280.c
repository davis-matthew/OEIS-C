/*
 * A154280  List of pairs (a(n),b(n)): f(n) = A004001(n); a(n) = f(n) +
 *          a(n-1); b(n) = f(n)*b(n-1).
 * https://oeis.org/A154280
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   f(n) = A004001(n); a(n) = f(n) + a(n-1), b(n) = f(n)*b(n-1),
 *            with a(0)=0, b(0)=1; the sequence is the flattened pairs
 *            (a(0),b(0)),(a(1),b(1)),... so term 2k is a(k) and term 2k+1 is
 *            b(k)
 * Range:     u8 n <= 16, u16 n <= 22, u32 n <= 32, u64 n <= 50, u128 n <= 82,
 *            big any n
 * Validated: full, pass, 1002 terms through n = 1001 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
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

seq_t a(idx_t n) {
  idx_t k = n / 2;
  seq_t sa = 0, sb = 1;
  if (k >= 1) {
    A004001_a(k);
    for (idx_t i = 1; i <= k; i++) {
      seq_t f = A004001_a(i);
      sa += f;
      sb *= f;
    }
  }
  return (n & 1) ? sb : sa;
}
