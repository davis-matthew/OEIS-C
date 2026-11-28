/*
 * A066079  Arises in detailed black hole state counting in loop quantum
 *          gravity.
 * https://oeis.org/A066079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = k(k+2) for the n-th k >= 1 whose squarefree part of
 *            k(k+2) is new; computed by scanning k with a hash set of
 *            squarefree parts
 * Range:     u8 n <= 14, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *A066079_res = 0;
static size_t A066079_cnt = 0, A066079_cap = 0;
static uint64_t *A066079_tab = 0;
static size_t A066079_tcap = 0, A066079_tn = 0;
static uint64_t A066079_k = 0;

static uint64_t A066079_sf(uint64_t m) {
    uint64_t r = 1, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e ^= 1; }
            if (e) r *= p;
        }
    }
    return r * m;
}

static uint64_t A066079_g(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static size_t A066079_h(uint64_t x, size_t cap) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    return (size_t)(x & (cap - 1));
}

static void A066079_ins_raw(uint64_t d) {
    size_t i = A066079_h(d, A066079_tcap);
    while (A066079_tab[i]) i = (i + 1) & (A066079_tcap - 1);
    A066079_tab[i] = d;
}

/* returns 1 if newly inserted */
static int A066079_insert(uint64_t d) {
    size_t i;
    if (A066079_tn * 2 >= A066079_tcap) {
        size_t oc = A066079_tcap, j;
        uint64_t *old = A066079_tab;
        A066079_tcap = oc ? oc * 2 : 1024;
        A066079_tab = (uint64_t *)calloc(A066079_tcap, sizeof(uint64_t));
        for (j = 0; j < oc; j++) if (old[j]) A066079_ins_raw(old[j]);
        free(old);
    }
    i = A066079_h(d, A066079_tcap);
    while (A066079_tab[i]) {
        if (A066079_tab[i] == d) return 0;
        i = (i + 1) & (A066079_tcap - 1);
    }
    A066079_tab[i] = d;
    A066079_tn++;
    return 1;
}

seq_t a(idx_t n) {
    while (A066079_cnt < (size_t)n) {
        uint64_t k = ++A066079_k;
        uint64_t s1 = A066079_sf(k), s2 = A066079_sf(k + 2);
        uint64_t g = A066079_g(s1, s2);
        uint64_t d = (s1 / g) * (s2 / g);
        if (A066079_insert(d)) {
            if (A066079_cnt == A066079_cap) {
                A066079_cap = A066079_cap ? A066079_cap * 2 : 256;
                A066079_res = (uint64_t *)realloc(A066079_res, A066079_cap * sizeof(uint64_t));
            }
            A066079_res[A066079_cnt++] = k;
        }
    }
    {
        seq_t m = (seq_t)A066079_res[(size_t)n - 1];
        return m * (m + 2);
    }
}
