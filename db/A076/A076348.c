/*
 * A076348  A076341(A005117(n)), imaginary part of squarefree numbers mapped
 *          as defined in A076340, A076341.
 * https://oeis.org/A076348
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Im(f(s)), s = A005117(n) = n-th squarefree number; f
 *            multiplicative with f(2)=(2,0), f(p)=(p-1,1) if p==1 (mod 4),
 *            f(p)=(p+1,-1) if p==3 (mod 4); complex product
 *            (a,b)*(c,d)=(ac-bd, ad+bc). Computed by search for squarefree
 *            numbers and trial-division factoring
 * Range:     i8 n <= 75, i16 n <= 75, i32 n <= 75, i64 n <= 75, i128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static bool A076348_sqfree(uint64_t k) {
    if (k % 4 == 0) return false;
    for (uint64_t i = 3; i * i <= k; i += 2)
        if (k % (i * i) == 0) return false;
    return true;
}

static uint64_t A076348_nth_sqfree(idx_t n) {
    static uint64_t *cache = 0;
    static idx_t size = 0, cap = 0;
    if (n > size) {
        if (n > cap) {
            idx_t nc = cap ? cap : 64;
            while (nc < n) nc *= 2;
            cache = (uint64_t *)realloc(cache, (size_t)nc * sizeof(uint64_t));
            cap = nc;
        }
        uint64_t k = size ? cache[size - 1] : 0;
        for (idx_t i = size; i < n; i++) {
            do { k++; } while (!A076348_sqfree(k));
            cache[i] = k;
        }
        size = n;
    }
    return cache[n - 1];
}

static void A076348_mul(seq_t *re, seq_t *im, uint64_t p) {
    seq_t x, y;
    if (p == 2) { x = 2; y = 0; }
    else if ((p & 3) == 1) { x = (seq_t)(p - 1); y = 1; }
    else { x = (seq_t)(p + 1); y = -1; }
    seq_t nr = *re * x - *im * y;
    seq_t ni = *re * y + *im * x;
    *re = nr;
    *im = ni;
}

seq_t a(idx_t n) {
    uint64_t s = A076348_nth_sqfree(n);
    seq_t re = 1, im = 0;
    for (uint64_t p = 2; p * p <= s; p++) {
        if (s % p != 0) continue;
        s /= p;
        A076348_mul(&re, &im, p);
    }
    if (s > 1) A076348_mul(&re, &im, s);
    return im;
}
