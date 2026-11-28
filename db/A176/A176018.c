/*
 * A176018  a(n) = binomial(A000460(n), 3).
 * https://oeis.org/A176018
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(A000460(n), 3), where A000460(n) = 3^n -
 *            (n+1)*2^n + n*(n+1)/2
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 7, u64 n <= 14, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 17 (2026-11-21)
 * Helpers:   ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/ipow_idx.h"

static seq_t A000460_a(idx_t n)
{
  seq_t p3 = ipow_idx((seq_t)3, n);
  seq_t p2 = ipow_idx((seq_t)2, n);
  seq_t term2 = ((seq_t)n + 1) * p2;
  seq_t term3;
  if (n % 2 == 0)
    term3 = (seq_t)(n / 2) * ((seq_t)n + 1);
  else
    term3 = (seq_t)n * (seq_t)((n + 1) / 2);
  return p3 + term3 - term2;
}

seq_t a(idx_t n)
{
  seq_t m = A000460_a(n);
  if (m < 3) return 0;
  seq_t x = m, y = m - 1, z = m - 2;
  /* divide by 3 first */
  if (x % 3 == 0) x /= 3;
  else if (y % 3 == 0) y /= 3;
  else z /= 3;
  /* then divide by 2 */
  if (x % 2 == 0) x /= 2;
  else if (y % 2 == 0) y /= 2;
  else z /= 2;
  return x * y * z;
}
