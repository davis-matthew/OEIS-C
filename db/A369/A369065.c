/*
 * A369065  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A344026(i) = A344026(j) for all i, j >= 0.
 * https://oeis.org/A369065
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A344026(n) =
 *            A003415(A005940(n+1)); computed by incremental first-occurrence
 *            labelling, with the derivative taken from the Doudna
 *            factorization
 * Range:     u8 n <= 57, u16 n <= 731, u32 n <= 63896, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A369065_vals = 0;
static size_t A369065_nv = 0, A369065_capv = 0;
static idx_t *A369065_rgs = 0;
static size_t A369065_nr = 0, A369065_capr = 0;

static seq_t A369065_deriv(idx_t i) {
    static unsigned pr[70];
    static int init = 0;
    if (!init) {
        int c = 0;
        for (unsigned x = 2; c < 70; x++) {
            int ok = 1;
            for (int j = 0; j < c; j++) {
                if (pr[j] * pr[j] > x) break;
                if (x % pr[j] == 0) { ok = 0; break; }
            }
            if (ok) pr[c++] = x;
        }
        init = 1;
    }
    int e[70];
    for (int k = 0; k < 70; k++) e[k] = 0;
    idx_t m = i;
    int k = 0;
    while (m > 0) {
        if (m & 1) { e[k]++; m = (m - 1) / 2; }
        else { m /= 2; k++; }
    }
    seq_t N = 1;
    for (int j = 0; j < 70; j++)
        for (int t = 0; t < e[j]; t++) N *= (seq_t)pr[j];
    seq_t d = 0;
    for (int j = 0; j < 70; j++)
        if (e[j] > 0) d += (seq_t)e[j] * (N / (seq_t)pr[j]);
    return d;
}

seq_t a(idx_t n) {
    while (A369065_nr <= (size_t)n) {
        idx_t i = (idx_t)A369065_nr;
        seq_t d = A369065_deriv(i);
        size_t found = A369065_nv;
        for (size_t j = 0; j < A369065_nv; j++) {
            if (A369065_vals[j] == d) { found = j; break; }
        }
        if (found == A369065_nv) {
            if (A369065_nv == A369065_capv) {
                size_t nc = A369065_capv ? A369065_capv * 2 : 1024;
                A369065_vals = mem_resize(seq_t, A369065_vals, nc);
                A369065_capv = nc;
            }
            A369065_vals[A369065_nv++] = d;
        }
        if (A369065_nr == A369065_capr) {
            size_t nc = A369065_capr ? A369065_capr * 2 : 1024;
            A369065_rgs = (idx_t *)realloc(A369065_rgs, nc * sizeof(idx_t));
            A369065_capr = nc;
        }
        A369065_rgs[A369065_nr++] = (idx_t)(found + 1);
    }
    return (seq_t)A369065_rgs[n];
}
