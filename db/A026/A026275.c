/*
 * A026275  Sum of numbers between the two n's in A026272.
 * https://oeis.org/A026275
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sum of A026272(j) for p < j < p+n+1, where p is the first
 *            position of n in A026272 (computed by simulating A026272: a
 *            value k first seen at position p recurs at p+k+1; otherwise take
 *            the least unused positive integer)
 * Range:     u8 n <= 15, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *S_A = NULL;    /* terms of A026272, 0-based storage */
static uint64_t *S_FP = NULL;   /* first position of each value */
static uint64_t *S_DUE = NULL;  /* value scheduled to appear at a position */
static size_t S_len = 0, S_cap = 0, S_dcap = 0;
static uint64_t S_next = 1;

static void S_ensure(size_t need) {
    if (need <= S_cap) return;
    size_t nc = S_cap ? S_cap : 64;
    while (nc < need) nc <<= 1;
    size_t nd = 2 * nc + 8;
    uint64_t *a = (uint64_t *)realloc(S_A, nc * sizeof(uint64_t));
    if (!a) exit(EXIT_FAILURE);
    S_A = a;
    uint64_t *f = (uint64_t *)realloc(S_FP, nc * sizeof(uint64_t));
    if (!f) exit(EXIT_FAILURE);
    memset(f + S_cap, 0, (nc - S_cap) * sizeof(uint64_t));
    S_FP = f;
    uint64_t *d = (uint64_t *)realloc(S_DUE, nd * sizeof(uint64_t));
    if (!d) exit(EXIT_FAILURE);
    memset(d + S_dcap, 0, (nd - S_dcap) * sizeof(uint64_t));
    S_DUE = d;
    S_cap = nc;
    S_dcap = nd;
}

static void S_step(void) {
    uint64_t pos = (uint64_t)S_len + 1;
    S_ensure((size_t)pos + 2);
    uint64_t k = S_DUE[pos];
    if (k == 0) {
        while (S_next < S_cap && S_FP[S_next] != 0) ++S_next;
        S_ensure((size_t)S_next + 2);
        k = S_next;
        S_FP[k] = pos;
        size_t t = (size_t)(pos + k + 1);
        S_ensure(t / 2 + 4);
        if (S_DUE[t] == 0 || S_DUE[t] > k) S_DUE[t] = k;
    }
    S_A[S_len++] = k;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    S_ensure((size_t)n + 2);
    while (S_FP[n] == 0 || S_len < (size_t)(S_FP[n] + n + 1)) {
        S_step();
        S_ensure((size_t)n + 2);
    }
    uint64_t p = S_FP[n];
    seq_t s = 0;
    for (uint64_t i = p + 1; i <= p + n; ++i) s += (seq_t)S_A[i - 1];
    return s;
}
