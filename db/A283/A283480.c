/*
 * A283480  Partial sums of A095901.
 * https://oeis.org/A283480
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} (A004001(k) mod 2), where A004001(1) =
 *            A004001(2) = 1, A004001(k) = A004001(A004001(k-1)) +
 *            A004001(k-A004001(k-1))
 * Range:     u8 n <= 552, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *A283480_ps = NULL;
static idx_t A283480_len = 0;

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (n >= A283480_len) {
    idx_t new_len = n + 1;
    if (new_len < 3) new_len = 3;
    uint32_t *h = (uint32_t *)calloc((size_t)new_len, sizeof(uint32_t));
    uint32_t *ps = (uint32_t *)calloc((size_t)new_len, sizeof(uint32_t));
    h[1] = 1;
    h[2] = 1;
    for (idx_t i = 3; i < new_len; i++) {
      idx_t p = (idx_t)h[i - 1];
      h[i] = h[p] + h[i - p];
    }
    ps[0] = 0;
    for (idx_t i = 1; i < new_len; i++) ps[i] = ps[i - 1] + (h[i] & 1u);
    free(h);
    if (A283480_ps) free(A283480_ps);
    A283480_ps = ps;
    A283480_len = new_len;
  }
  return (seq_t)A283480_ps[n];
}
