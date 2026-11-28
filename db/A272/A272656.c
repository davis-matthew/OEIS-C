/*
 * A272656  Bisection of A003319: a(n) = A003319(2n).
 * https://oeis.org/A272656
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003319(2n), where A003319(m) = m! - Sum_{k=1..m-1}
 *            k!*A003319(m-k), A003319(0) = 1
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 10, u128 n <= 17,
 *            big any n
 * Validated: full, pass, 225 terms through n = 224 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A272656_memo = NULL;
static seq_t *A272656_fact = NULL;
static idx_t A272656_len = 0;
static idx_t A272656_cap = 0;

static void A272656_grow(idx_t need) {
    idx_t newcap = A272656_cap ? A272656_cap : 64;
    while (newcap < need + 1) newcap *= 2;
    seq_t *nm = mem_new(seq_t, newcap);
    seq_t *nf = mem_new(seq_t, newcap);
    for (idx_t i = 0; i < A272656_len; i++) {
        nm[i] = A272656_memo[i];
        nf[i] = A272656_fact[i];
    }
    if (A272656_memo) mem_free(A272656_memo);
    if (A272656_fact) mem_free(A272656_fact);
    A272656_memo = nm;
    A272656_fact = nf;
    A272656_cap = newcap;
}

static seq_t A272656_conn(idx_t n) {
    if (A272656_len == 0) {
        A272656_grow(1);
        A272656_fact[0] = (seq_t)1;
        A272656_memo[0] = (seq_t)1;
        A272656_len = 1;
    }
    if (n >= A272656_cap) A272656_grow(n);
    while (A272656_len <= n) {
        idx_t i = A272656_len;
        A272656_fact[i] = A272656_fact[i - 1] * (seq_t)i;
        seq_t result = A272656_fact[i];
        for (idx_t k = 1; k < i; k++) {
            result -= A272656_fact[k] * A272656_memo[i - k];
        }
        A272656_memo[i] = result;
        A272656_len = i + 1;
    }
    return A272656_memo[n];
}

seq_t a(idx_t n) {
    return A272656_conn(2 * n);
}
