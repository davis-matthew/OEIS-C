/*
 * A283481  Positions of odd terms in A004001.
 * https://oeis.org/A283481
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position k of the n-th odd term of A004001, where
 *            A004001(k) = A004001(A004001(k-1)) + A004001(k-A004001(k-1)),
 *            A004001(1)=A004001(2)=1; computed by scanning
 * Range:     u8 n <= 115, u16 n <= 8121, u32 n <= 8121, u64 n <= 8121,
 *            u128 n <= 8121, big any n
 * Validated: full, pass, 8121 terms through n = 8121 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A004001_v = NULL;
static idx_t A004001_len = 0;   /* values computed: indices 1..A004001_len */
static idx_t A004001_cap = 0;
static idx_t *A283481_pos = NULL;
static idx_t A283481_cnt = 0;
static idx_t A283481_pcap = 0;

static void A283481_push(idx_t k) {
  if (A283481_cnt >= A283481_pcap) {
    idx_t nc = A283481_pcap ? A283481_pcap * 2 : 1024;
    idx_t *np = mem_new(idx_t, nc);
    for (idx_t i = 0; i < A283481_cnt; i++) np[i] = A283481_pos[i];
    if (A283481_pos) mem_free(A283481_pos);
    A283481_pos = np;
    A283481_pcap = nc;
  }
  A283481_pos[A283481_cnt++] = k;
}

static void A283481_grow_vals(void) {
  idx_t nc = A004001_cap ? A004001_cap * 2 : 4096;
  seq_t *nv = mem_new(seq_t, nc + 1);
  for (idx_t i = 0; i <= A004001_len; i++) nv[i] = A004001_v[i];
  if (A004001_v) mem_free(A004001_v);
  A004001_v = nv;
  A004001_cap = nc;
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (A004001_v == NULL) {
    A004001_cap = 0;
    A004001_len = 0;
    A004001_v = mem_new(seq_t, 4097);
    A004001_cap = 4096;
    A004001_v[1] = 1;
    A004001_v[2] = 1;
    A004001_len = 2;
    A283481_push(1);
    A283481_push(2);
  }
  while (A283481_cnt < n) {
    idx_t i = A004001_len + 1;
    if (i > A004001_cap) A283481_grow_vals();
    idx_t i1 = (idx_t)A004001_v[i - 1];
    A004001_v[i] = A004001_v[i1] + A004001_v[i - i1];
    A004001_len = i;
    if ((A004001_v[i] & 1) == 1) A283481_push(i);
  }
  return (seq_t)A283481_pos[n - 1];
}
