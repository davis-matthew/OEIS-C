/*
 * A172453  Triangle T(n, k) = round( A172452(n)/(A172452(k)*A172452(n-k)) ),
 *          read by rows.
 * https://oeis.org/A172453
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy, less
 * Formula:   T(n, k) = round( c(n)/(c(k)*c(n-k)) ), where c(n) =
 *            Product_{j=1..n} A004001(j), c(0) = 1, A004001(1) = A004001(2) =
 *            1, A004001(m) = A004001(A004001(m-1)) + A004001(m-A004001(m-1));
 *            exact .5 ties are rounded to the even neighbour (Mathematica
 *            Round); read by rows
 * Range:     u8 n <= 70, u16 n <= 218, u32 n <= 677, u64 n <= 1325,
 *            u128 n <= 1325, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
  idx_t r = 0;
  while ((r + 1) * (r + 2) / 2 <= n) r++;
  idx_t k = n - r * (r + 1) / 2;
  idx_t m = r - k;

  /* Hofstadter-Conway $10000 sequence values h[1..r] */
  idx_t *h = (idx_t *)malloc((size_t)(r + 3) * sizeof(idx_t));
  long long *e = (long long *)calloc((size_t)(r + 3), sizeof(long long));
  h[0] = 0; h[1] = 1; h[2] = 1;
  for (idx_t i = 3; i <= r; i++) h[i] = h[h[i - 1]] + h[i - h[i - 1]];

  /* exponent of each prime in c(r)/(c(k)*c(m)) */
  for (idx_t j = 1; j <= r; j++) {
    long long w = 1 - (j <= k ? 1 : 0) - (j <= m ? 1 : 0);
    if (w == 0) continue;
    idx_t v = h[j];
    for (idx_t p = 2; p * p <= v; p++) {
      while (v % p == 0) { e[p] += w; v /= p; }
    }
    if (v > 1) e[v] += w;
  }

  seq_t P = 1, Q = 1;
  for (idx_t p = 2; p <= r; p++) {
    long long x = e[p];
    while (x > 0) { P *= (seq_t)p; x--; }
    while (x < 0) { Q *= (seq_t)p; x++; }
  }
  free(h);
  free(e);

  seq_t q = P / Q;
  seq_t rem = P % Q;
  seq_t other = Q - rem;
  if (rem > other) {
    q++;
  } else if (rem == other && rem != 0) {
    /* exact half: round half to even */
    if (q % 2 != 0) q++;
  }
  return q;
}
