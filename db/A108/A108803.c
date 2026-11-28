/*
 * A108803  A108802 read mod 4.
 * https://oeis.org/A108803
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000712(n-1) mod 4, where A000712(m) = Sum_{k=0..m}
 *            p(k)*p(m-k), p = partition numbers (Euler pentagonal
 *            recurrence), all computed mod 4
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned char *P4 = 0;
static idx_t P4len = 0;

static void ensure_p4(idx_t n) {
  idx_t need = n + 1;
  if (need <= P4len) return;
  idx_t newlen = need;
  if (newlen < 2 * P4len) newlen = 2 * P4len;
  unsigned char *q = (unsigned char *)malloc((size_t)newlen);
  for (idx_t i = 0; i < P4len; i++) q[i] = P4[i];
  idx_t start = P4len;
  if (start == 0) { q[0] = 1; start = 1; }
  for (idx_t m = start; m < newlen; m++) {
    unsigned pos = 0, neg = 0;
    for (idx_t k = 1;; k++) {
      idx_t g1 = k * (3 * k - 1) / 2;
      if (g1 > m) break;
      idx_t g2 = g1 + k;
      unsigned s = q[m - g1];
      if (g2 <= m) s += q[m - g2];
      if (k & 1) pos += s; else neg += s;
    }
    q[m] = (unsigned char)((pos + 4 * ((neg + 3) / 4) - neg) & 3u);
  }
  free(P4);
  P4 = q;
  P4len = newlen;
}

seq_t a(idx_t n) {
  idx_t m = n - 1;
  ensure_p4(m);
  unsigned r = 0;
  for (idx_t k = 0; k <= m; k++) {
    r += (unsigned)P4[k] * (unsigned)P4[m - k];
    r &= 3u;
  }
  return (seq_t)r;
}
