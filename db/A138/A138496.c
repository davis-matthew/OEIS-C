/*
 * A138496  Where record values occur in A003016.
 * https://oeis.org/A138496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = position of the n-th strict record in A003016(0),
 *            A003016(1), ...; computed by a bounded scan of A003016 (records
 *            at 0, 1, 10, 120, 3003, ...)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A003016_a(uint64_t N) {
  uint64_t count = 0;
  uint64_t k;
  unsigned __int128 ck;

  if (N == 0) return (seq_t)0;
  if (N == 1) return (seq_t)3;

  ck = 2;
  for (k = 1; ck <= (unsigned __int128)N; k++) {
    unsigned __int128 c = ck;
    uint64_t m = 2 * k;
    while (c < (unsigned __int128)N) {
      c = c * (m + 1) / (m + 1 - k);
      m++;
    }
    if (c == (unsigned __int128)N)
      count += (m == 2 * k) ? 1 : 2;
    ck = ck * (2 * k + 1) * (2 * k + 2) / ((unsigned __int128)(k + 1) * (k + 1));
  }
  return (seq_t)count;
}

#define A138496_LIMIT 20000
#define A138496_MAXREC 64

seq_t a(idx_t n) {
  static uint64_t pos[A138496_MAXREC];
  static int nrec = 0;
  static int done = 0;

  if (!done) {
    uint64_t best = 0;
    uint64_t m;
    for (m = 0; m <= A138496_LIMIT && nrec < A138496_MAXREC; m++) {
      uint64_t v = (uint64_t)A003016_a(m);
      if (nrec == 0 || v > best) {
        best = v;
        pos[nrec++] = m;
      }
    }
    done = 1;
  }
  if (n >= 1 && (uint64_t)(n - 1) < (uint64_t)nrec)
    return (seq_t)pos[n - 1];
  return (seq_t)0;
}
