/*
 * A132087  Where record values occur in A132085.
 * https://oeis.org/A132087
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th strict record (first occurrence) in
 *            A132085; computed by enumerating partitions with a range-add
 *            difference array, doubling the limit as needed
 * Range:     u8 n <= 32, u16 n <= 2429, u32 n <= 2429, u64 n <= 2429,
 *            u128 n <= 2429, big any n
 * Validated: full, pass, 2429 terms through n = 2429 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A132087_lim;
static int64_t *A132087_diff;
static uint64_t *A132087_rec = 0;
static size_t A132087_nrec = 0;
static uint64_t A132087_have = 0;

static void A132087_enum(uint64_t S, uint64_t p) {
    uint64_t mn = (p + 1) * (p + 1);
    if (S + mn <= A132087_lim) {
        A132087_diff[S + mn] += 1;
        A132087_diff[A132087_lim + 1] -= 1;
    } else {
        return;
    }
    for (uint64_t q = mn; S + q + (q + 1) * (q + 1) <= A132087_lim; q++) {
        A132087_enum(S + q, q);
    }
}

static void A132087_build(uint64_t L) {
    A132087_lim = L;
    A132087_diff = (int64_t *)calloc((size_t)L + 2, sizeof(int64_t));
    A132087_enum(0, 0);
    free(A132087_rec);
    A132087_rec = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L + 2));
    A132087_nrec = 0;
    int64_t run = 0, best = -1;
    for (uint64_t m = 1; m <= L; m++) {
        run += A132087_diff[m];
        if (run > best) {
            best = run;
            A132087_rec[A132087_nrec++] = m;
        }
    }
    free(A132087_diff);
    A132087_have = L;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (A132087_have == 0) A132087_build(4096);
    while ((uint64_t)n > A132087_nrec) {
        /* last record may be unreliable only if more records exist beyond; records found are exact */
        A132087_build(A132087_have * 2);
    }
    return (seq_t)A132087_rec[n - 1];
}
