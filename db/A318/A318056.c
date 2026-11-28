/*
 * A318056  Let b(1) = b(2) = 1; for n >= 3, b(n) = n - b(t(n)) - b(n-t(n-1))
 *          where t = A004001. a(n) = 2*b(n) - n.
 * https://oeis.org/A318056
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = 2*b(n) - n, where b(1) = b(2) = 1, b(n) = n - b(t(n)) -
 *            b(n - t(n-1)) for n >= 3, and t = A004001 (t(1) = t(2) = 1, t(n)
 *            = t(t(n-1)) + t(n-t(n-1)))
 * Range:     i8 n <= 512, i16 n <= 32768, i32 n <= 32768, i64 n <= 32768,
 *            i128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *hb_cache = NULL;
static idx_t hb_len = 0;

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (n >= hb_len) {
    idx_t new_len = n + 1;
    if (new_len < 16) new_len = 16;
    if (hb_cache) { mem_free(hb_cache); hb_cache = NULL; }
    hb_cache = mem_new(seq_t, new_len);
    idx_t *t = (idx_t *)malloc(sizeof(idx_t) * (size_t)new_len);
    t[0] = 0; t[1] = 1; t[2] = 1;
    for (idx_t i = 3; i < new_len; i++) {
      idx_t p = t[i - 1];
      t[i] = t[p] + t[i - p];
    }
    hb_cache[1] = 1;
    hb_cache[2] = 1;
    for (idx_t i = 3; i < new_len; i++) {
      idx_t i1 = t[i];
      idx_t i2 = i - t[i - 1];
      hb_cache[i] = (seq_t)i - hb_cache[i1] - hb_cache[i2];
    }
    free(t);
    hb_len = new_len;
  }
  return (seq_t)2 * hb_cache[n] - (seq_t)n;
}
