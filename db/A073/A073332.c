/*
 * A073332  Composite solutions to S(n) = rad(n), where S() is A002034 and
 *          rad() is A007947.
 * https://oeis.org/A073332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite k with A002034(k) = A007947(k); found by a
 *            memoized search upward over k
 * Range:     u8 n <= 11, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static bool A073332_check(seq_t m) {
    seq_t rad = 1, S = 0;
    int omega_total = 0;
    seq_t t = m;
    for (seq_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            seq_t k = 0;
            while (t % p == 0) { t /= p; k++; }
            omega_total += (int)k;
            rad *= p;
            seq_t s = 0, cnt = 0;
            while (cnt < k) {
                s += p;
                seq_t u = s;
                while (u % p == 0) { u /= p; cnt++; }
            }
            if (s > S) S = s;
        }
    }
    if (t > 1) {
        omega_total++;
        rad *= t;
        if (t > S) S = t;
    }
    if (omega_total < 2) return false; /* primes (and 1) excluded */
    return S == rad;
}

static seq_t *A073332_cache = 0;
static size_t A073332_cap = 0;
static size_t A073332_cnt = 0;
static seq_t A073332_next = 4;

seq_t a(idx_t n) {
    size_t need = (size_t)n;
    while (A073332_cnt < need) {
        if (A073332_cnt == A073332_cap) {
            size_t nc = A073332_cap ? A073332_cap * 2 : 64;
            if (A073332_cache == 0) {
                A073332_cache = mem_new(seq_t, nc);
            } else {
                A073332_cache = mem_resize(seq_t, A073332_cache, nc);
            }
            A073332_cap = nc;
        }
        while (!A073332_check(A073332_next)) A073332_next++;
        A073332_cache[A073332_cnt++] = A073332_next;
        A073332_next++;
    }
    return A073332_cache[need - 1];
}
