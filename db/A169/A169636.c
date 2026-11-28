/*
 * A169636  a(n) is the number of permutations of the first n terms of the
 *          Hofstadter-Conway $10000 sequence (A004001).
 * https://oeis.org/A169636
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n+1)! / prod_k c_k!, where c_k = number of occurrences
 *            of k among A004001(0..n), with A004001(0)=0 and
 *            A004001(1)=A004001(2)=1, A004001(m) = A004001(A004001(m-1)) +
 *            A004001(m-A004001(m-1))
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
  size_t len = (size_t)n + 3;
  uint64_t *h = (uint64_t *)malloc(len * sizeof(uint64_t));
  uint64_t *cnt = (uint64_t *)malloc(len * sizeof(uint64_t));
  size_t i;
  for (i = 0; i < len; i++) { h[i] = 0; cnt[i] = 0; }
  h[1] = 1; h[2] = 1;
  for (i = 3; i <= (size_t)n; i++) {
    uint64_t p = h[i - 1];
    h[i] = h[p] + h[i - p];
  }
  cnt[0] = 1;
  for (i = 1; i <= (size_t)n; i++) cnt[h[i]]++;

  seq_t r = 1;
  uint64_t tot = 0;
  for (i = 0; i < len; i++) {
    uint64_t c = cnt[i];
    if (c == 0) continue;
    for (uint64_t j = 1; j <= c; j++) {
      r = r * (seq_t)(tot + j) / (seq_t)j;
    }
    tot += c;
  }
  free(h);
  free(cnt);
  return r;
}
