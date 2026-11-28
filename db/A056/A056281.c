/*
 * A056281  Number of primitive (aperiodic) word structures of length n which
 *          contain exactly five different symbols.
 * https://oeis.org/A056281
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} mu(d)*S(n/d,5), where S(m,5) = A000481(m) =
 *            5*S(m-1,5) + S(m-1,4)
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 16, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static int A056281_mu(idx_t m) {
  int r = 1;
  idx_t p;
  for (p = 2; p * p <= m; p++) {
    if (m % p == 0) {
      m /= p;
      if (m % p == 0) return 0;
      r = -r;
    }
  }
  if (m > 1) r = -r;
  return r;
}

seq_t a(idx_t n) {
  seq_t s[6];
  seq_t *t;
  seq_t pos = 0, neg = 0;
  idx_t i, d;
  int k;

  if (n < 5) return 0;

  t = mem_new(seq_t, (size_t)n + 1);
  s[0] = 0; s[1] = 1; s[2] = 15; s[3] = 25; s[4] = 10; s[5] = 1;
  t[5] = s[5];
  for (i = 6; i <= n; i++) {
    for (k = 5; k >= 1; k--) {
      s[k] = (seq_t)k * s[k] + s[k - 1];
    }
    t[i] = s[5];
  }

  for (d = 1; d <= n; d++) {
    if (n % d != 0) continue;
    if (n / d < 5) continue;
    int m = A056281_mu(d);
    if (m == 1) pos += t[n / d];
    else if (m == -1) neg += t[n / d];
  }

  seq_t res = pos - neg;
  mem_free(t);
  return res;
}
