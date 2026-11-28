/*
 * A283470  a(n) = A004001(A004001(n-1)) XOR A004001(n-A004001(n-1)), a(1) =
 *          a(2) = 1.
 * https://oeis.org/A283470
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A004001(A004001(n-1)) XOR A004001(n-A004001(n-1)), where
 *            A004001(n) = A004001(A004001(n-1)) + A004001(n-A004001(n-1)),
 *            A004001(1) = A004001(2) = 1; a(1) = a(2) = 1
 * Range:     u8 n <= 512, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A283470_hc = NULL;
static idx_t A283470_len = 0;

static void A283470_build(idx_t n) {
  if (n < A283470_len) return;
  idx_t new_len = n + 3;
  if (new_len < 16) new_len = 16;
  if (A283470_hc) mem_free(A283470_hc);
  A283470_hc = mem_new(seq_t, new_len);
  A283470_hc[1] = 1;
  A283470_hc[2] = 1;
  for (idx_t i = 3; i < new_len; i++) {
    idx_t p = (idx_t)A283470_hc[i - 1];
    A283470_hc[i] = A283470_hc[p] + A283470_hc[i - p];
  }
  A283470_len = new_len;
}

seq_t a(idx_t n) {
  if (n < 3) return 1;
  A283470_build(n);
  idx_t p = (idx_t)A283470_hc[n - 1];
  seq_t x = A283470_hc[p];
  seq_t y = A283470_hc[n - p];
  return x ^ y;
}
