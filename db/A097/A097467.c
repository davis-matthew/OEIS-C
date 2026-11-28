/*
 * A097467  Permutation of natural numbers inverse to A097465.
 * https://oeis.org/A097467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A097465(k) = n, where A097465(1) = 1 and
 *            A097465(m) is the smallest unused positive integer coprime to
 *            A097465(m-1) and not equal to A097465(m-1) +- 1; computed by
 *            generating A097465 until n appears
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static size_t *A097467_P = NULL;
static size_t A097467_cap = 0;

static void A097467_grow(size_t need) {
    if (need < A097467_cap) return;
    size_t nc = A097467_cap;
    while (nc <= need) nc *= 2;
    size_t *t = (size_t *)realloc(A097467_P, nc * sizeof(size_t));
    memset(t + A097467_cap, 0, (nc - A097467_cap) * sizeof(size_t));
    A097467_P = t;
    A097467_cap = nc;
}

seq_t a(idx_t n) {
    static size_t len = 0;
    static seq_t last = 0;
    static size_t lo = 2;

    if (A097467_P == NULL) {
        A097467_cap = 1024;
        A097467_P = (size_t *)calloc(A097467_cap, sizeof(size_t));
        A097467_P[1] = 1;
        len = 1;
        last = (seq_t)1;
        lo = 2;
    }
    A097467_grow((size_t)n + 1);
    while (A097467_P[(size_t)n] == 0) {
        size_t c = lo;
        for (;;) {
            A097467_grow(c + 1);
            if (!A097467_P[c] && (seq_t)c != last + (seq_t)1 &&
                (seq_t)c != last - (seq_t)1 &&
                gcd((seq_t)c, last) == 1)
                break;
            c++;
        }
        len++;
        A097467_P[c] = len;
        last = (seq_t)c;
        for (;;) {
            A097467_grow(lo + 1);
            if (!A097467_P[lo]) break;
            lo++;
        }
    }
    return (seq_t)A097467_P[(size_t)n];
}
