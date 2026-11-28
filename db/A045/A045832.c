/*
 * A045832  a(n) = A005889(n)/3.
 * https://oeis.org/A045832
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005889(n)/3 = Sum_{k in Z} c(n-2*k^2), where c(m) =
 *            d_{1,3}(m) - d_{2,3}(m) if m == 1 (mod 3), else 0
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A045832_c(idx_t m) {
  long long c = 0;
  idx_t d;
  if (m == 0 || m % 3 != 1) return 0;
  for (d = 1; d * d <= m; d++) {
    if (m % d == 0) {
      idx_t e = m / d;
      if (d % 3 == 1) c++;
      else if (d % 3 == 2) c--;
      if (e != d) {
        if (e % 3 == 1) c++;
        else if (e % 3 == 2) c--;
      }
    }
  }
  return c;
}

seq_t a(idx_t n) {
  seq_t s = 0;
  idx_t k;
  s += (seq_t)A045832_c(n);
  for (k = 1; 2 * k * k < n; k++) {
    s += (seq_t)(2 * A045832_c(n - 2 * k * k));
  }
  return s;
}
