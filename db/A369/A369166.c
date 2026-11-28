/*
 * A369166  Numbers k such that A000688(k) = A000688(k+1).
 * https://oeis.org/A369166
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k such that A000688(k) = A000688(k+1), where
 *            A000688(k) = Product_{p^e || k} A000041(e); found by a
 *            incremental scan with trial-division factoring
 * Range:     u8 n <= 95, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A369166_part[64];
static int A369166_part_init = 0;

static uint64_t A369166_f(uint64_t n) {
    uint64_t r = 1;
    for (uint64_t p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            r *= A369166_part[e];
        }
    }
    return r;
}

static idx_t *A369166_terms = 0;
static size_t A369166_cnt = 0, A369166_cap = 0;
static uint64_t A369166_next = 1, A369166_fcur = 1;

seq_t a(idx_t n) {
    if (!A369166_part_init) {
        for (int i = 0; i < 64; i++) A369166_part[i] = 0;
        A369166_part[0] = 1;
        for (int part = 1; part < 64; part++)
            for (int i = part; i < 64; i++)
                A369166_part[i] += A369166_part[i - part];
        A369166_part_init = 1;
    }
    while (A369166_cnt < n) {
        uint64_t f1 = A369166_f(A369166_next + 1);
        if (f1 == A369166_fcur) {
            if (A369166_cnt == A369166_cap) {
                A369166_cap = A369166_cap ? A369166_cap * 2 : 1024;
                A369166_terms = (idx_t *)realloc(A369166_terms, A369166_cap * sizeof(idx_t));
            }
            A369166_terms[A369166_cnt++] = (idx_t)A369166_next;
        }
        A369166_fcur = f1;
        A369166_next++;
    }
    return (seq_t)A369166_terms[n - 1];
}
