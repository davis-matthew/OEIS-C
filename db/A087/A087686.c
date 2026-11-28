/*
 * A087686  Elements of A004001 that repeat consecutively.
 * https://oeis.org/A087686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th value m occurring at least twice in A004001, where
 *            A004001(n) = A004001(A004001(n-1)) + A004001(n-A004001(n-1)),
 *            A004001(1) = A004001(2) = 1; found by generating A004001 and
 *            scanning runs of equal values
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *rp_seq = NULL;
static idx_t rp_len = 0, rp_cap = 0;
static seq_t *rp_rep = NULL;
static idx_t rp_rep_len = 0, rp_rep_cap = 0;
static seq_t rp_run_val = 0;
static idx_t rp_run_len = 0;

static void rp_push_rep(seq_t v) {
  if (rp_rep_len >= rp_rep_cap) {
    idx_t nc = rp_rep_cap ? rp_rep_cap * 2 : 64;
    seq_t *p = mem_new(seq_t, nc);
    for (idx_t i = 0; i < rp_rep_len; i++) p[i] = rp_rep[i];
    if (rp_rep) mem_free(rp_rep);
    rp_rep = p;
    rp_rep_cap = nc;
  }
  rp_rep[rp_rep_len++] = v;
}

static void rp_step(void) {
  if (rp_len >= rp_cap) {
    idx_t nc = rp_cap ? rp_cap * 2 : 64;
    seq_t *p = mem_new(seq_t, nc);
    for (idx_t i = 0; i < rp_len; i++) p[i] = rp_seq[i];
    if (rp_seq) mem_free(rp_seq);
    rp_seq = p;
    rp_cap = nc;
  }
  if (rp_len == 0) {
    rp_seq[0] = 0;
    rp_seq[1] = 1;
    rp_seq[2] = 1;
    rp_len = 3;
    rp_run_val = 1;
    rp_run_len = 2;
    return;
  }
  idx_t i = rp_len;
  idx_t p = (idx_t)rp_seq[i - 1];
  seq_t v = rp_seq[p] + rp_seq[i - p];
  rp_seq[i] = v;
  rp_len++;
  if (v == rp_run_val) {
    rp_run_len++;
  } else {
    if (rp_run_len >= 2) rp_push_rep(rp_run_val);
    rp_run_val = v;
    rp_run_len = 1;
  }
}

seq_t a(idx_t n) {
  if (n < 1) return 0;
  if (rp_len == 0) rp_step();
  while (rp_rep_len < n) rp_step();
  return rp_rep[n - 1];
}
