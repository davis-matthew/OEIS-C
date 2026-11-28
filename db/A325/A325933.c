/*
 * A325933  Partial sums of A325931.
 * https://oeis.org/A325933
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 0; a(n) = a(n-1) + s(n), where s(n) = 1 if A076042(n-1) <
 *            n^2 else -1, with A076042(0) = 0 and A076042(n) = A076042(n-1) +
 *            s(n)*n^2
 * Range:     u8 n <= 12, u16 n <= 183, u32 n <= 51989, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65537 terms through n = 65536 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A325933_sums = NULL;
static size_t A325933_len = 0;
static size_t A325933_cap = 0;
static seq_t A325933_h = 0; /* A076042 at index A325933_len-1 */

seq_t a(idx_t n) {
    while (A325933_len <= (size_t)n) {
        if (A325933_len == A325933_cap) {
            size_t nc = A325933_cap ? A325933_cap * 2 : 64;
            seq_t *t = mem_resize(seq_t, A325933_sums, nc);
            if (!t) exit(1);
            A325933_sums = t;
            A325933_cap = nc;
        }
        if (A325933_len == 0) {
            A325933_sums[0] = 0;
            A325933_h = 0;
            A325933_len = 1;
            continue;
        }
        seq_t i = (seq_t)A325933_len;
        seq_t sq = i * i;
        seq_t prev = A325933_sums[A325933_len - 1];
        if (A325933_h < sq) {
            A325933_h = A325933_h + sq;
            A325933_sums[A325933_len] = prev + 1;
        } else {
            A325933_h = A325933_h - sq;
            A325933_sums[A325933_len] = prev - 1;
        }
        A325933_len++;
    }
    return A325933_sums[(size_t)n];
}
