/*
 * A286569  Restricted growth sequence transform of "Hofstadter chaotic
 *          heart", A284019 (= A004001(n) - A005185(n)).
 * https://oeis.org/A286569
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A284019(n) =
 *            A004001(n) - A005185(n); a(1)=1, a value seen before at m<n gets
 *            a(m), a new value gets 1 + max of earlier terms
 * Range:     u8 n <= 385, u16 n <= 36170, u32 n <= 35477, u64 n <= 35603,
 *            u128 n <= 32682, big n <= 15060
 * Validated: full, timeout, 15060 terms through n = 15060 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *rgs_res = NULL;
static idx_t rgs_len = 0;

static void rgs_build(idx_t n) {
  idx_t sz = n + 3;
  seq_t *H = mem_new(seq_t, sz);
  seq_t *Q = mem_new(seq_t, sz);
  seq_t *sgn = mem_new(seq_t, sz);
  seq_t *mag = mem_new(seq_t, sz);
  seq_t *res = mem_new(seq_t, sz);
  idx_t d = 0;
  H[1] = 1; H[2] = 1; Q[1] = 1; Q[2] = 1;
  for (idx_t i = 3; i <= n; i++) {
    idx_t h1 = (idx_t)(long long)H[i - 1];
    H[i] = H[h1] + H[i - h1];
    idx_t q1 = i - (idx_t)(long long)Q[i - 1];
    idx_t q2 = i - (idx_t)(long long)Q[i - 2];
    Q[i] = Q[q1] + Q[q2];
  }
  for (idx_t i = 1; i <= n; i++) {
    seq_t s, m;
    if (H[i] >= Q[i]) { s = 0; m = H[i] - Q[i]; }
    else { s = 1; m = Q[i] - H[i]; }
    idx_t j;
    for (j = 0; j < d; j++) {
      if (sgn[j] == s && mag[j] == m) break;
    }
    if (j == d) {
      sgn[d] = s; mag[d] = m;
      d++;
    }
    res[i] = (seq_t)(j + 1);
  }
  mem_free(H); mem_free(Q); mem_free(sgn); mem_free(mag);
  if (rgs_res) mem_free(rgs_res);
  rgs_res = res;
  rgs_len = n + 1;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (n >= rgs_len) rgs_build(n);
  return rgs_res[n];
}
