/*
 * A254649  a(1) = A007376(1) = 1, n > 1: a(n) = smallest number not occurring
 *          earlier, that is the sum of unused next consecutive terms of
 *          A007376.
 * https://oeis.org/A254649
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   greedy simulation: walk the digit stream of A007376
 *            (1,2,...,9,1,0,1,1,...); a(n) = first partial sum of the next
 *            unused digits that is positive and not yet a term; those digits
 *            are then used up. a(1) = 1
 * Range:     u8 n <= 252, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A254649_terms = 0;
static size_t A254649_cnt = 0, A254649_cap = 0;
static unsigned char *A254649_used = 0;
static size_t A254649_usedcap = 0;
static uint64_t A254649_k = 1;
static int A254649_digs[24];
static int A254649_nd = 1, A254649_pos = 0;
static int A254649_init = 0;

static int A254649_next_digit(void) {
    if (A254649_pos == A254649_nd) {
        A254649_k++;
        uint64_t t = A254649_k;
        int len = 0, tmp[24];
        while (t) { tmp[len++] = (int)(t % 10); t /= 10; }
        for (int i = 0; i < len; i++) A254649_digs[i] = tmp[len - 1 - i];
        A254649_nd = len;
        A254649_pos = 0;
    }
    return A254649_digs[A254649_pos++];
}

static int A254649_is_used(uint64_t v) {
    return v < A254649_usedcap && A254649_used[v];
}

static void A254649_mark(uint64_t v) {
    if (v >= A254649_usedcap) {
        size_t nc = A254649_usedcap ? A254649_usedcap : 1024;
        while (nc <= v) nc *= 2;
        A254649_used = (unsigned char *)realloc(A254649_used, nc);
        memset(A254649_used + A254649_usedcap, 0, nc - A254649_usedcap);
        A254649_usedcap = nc;
    }
    A254649_used[v] = 1;
}

seq_t a(idx_t n) {
    if (!A254649_init) {
        A254649_init = 1;
        A254649_digs[0] = 1;
        A254649_mark(0); /* 0 is not a positive integer: never a term */
    }
    while (A254649_cnt < (size_t)n) {
        uint64_t sum = 0;
        for (;;) {
            sum += (uint64_t)A254649_next_digit();
            if (!A254649_is_used(sum)) break;
        }
        A254649_mark(sum);
        if (A254649_cnt == A254649_cap) {
            A254649_cap = A254649_cap ? A254649_cap * 2 : 1024;
            A254649_terms = (uint64_t *)realloc(A254649_terms, A254649_cap * sizeof(uint64_t));
        }
        A254649_terms[A254649_cnt++] = sum;
    }
    return (seq_t)A254649_terms[n - 1];
}
