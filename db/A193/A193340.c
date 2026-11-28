/*
 * A193340  Terms of A001783 which are smaller than the preceding term in that
 *          sequence.
 * https://oeis.org/A193340
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the n-th term of A001783 smaller than its predecessor,
 *            with a(1)=1; found by scanning m>=3 and comparing log-products
 *            of A001783(m) and A001783(m-1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

static idx_t A193340_gcd(idx_t x, idx_t y) {
  while (y) { idx_t t = x % y; x = y; y = t; }
  return x;
}

static long double A193340_lg(idx_t m) {
  long double s = 0;
  for (idx_t k = 1; k < m; k++)
    if (A193340_gcd(k, m) == 1) s += logl((long double)k);
  return s;
}

static seq_t A193340_prod(idx_t m) {
  seq_t r = 1;
  for (idx_t k = 1; k < m; k++)
    if (A193340_gcd(k, m) == 1) r *= (seq_t)k;
  return r;
}

seq_t a(idx_t n) {
  static idx_t *list = 0;
  static size_t cnt = 0, cap = 0;
  static idx_t next = 3;
  static long double prev = 0; /* log A001783(next-1); A001783(2)=1 */
  if (n == 1) return (seq_t)1;
  size_t need = (size_t)(n - 1);
  while (cnt < need) {
    long double cur = A193340_lg(next);
    if (cur < prev) {
      if (cnt == cap) {
        cap = cap ? cap * 2 : 64;
        list = (idx_t *)realloc(list, cap * sizeof(idx_t));
      }
      list[cnt++] = next;
    }
    prev = cur;
    next++;
  }
  return A193340_prod(list[need - 1]);
}
