/*
 * A372095  a(n) = 3-adic valuation of A008336(3*n).
 * https://oeis.org/A372095
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A007949(A008336(3*n)); computed by tracking prime
 *            exponents of A008336(m) (b(1)=1, b(m+1) = b(m)/m if m | b(m),
 *            else b(m)*m) and reading off the exponent of 3
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int *ex_arr = NULL;     /* exponent of prime p in current A008336 value, indexed by p */
static size_t ex_cap = 0;
static int *v3_arr = NULL;     /* v3_arr[m] = 3-adic valuation of A008336(m) */
static size_t v3_cap = 0;
static size_t cur_m = 0;       /* v3_arr valid for 1..cur_m */

static void advance_to(size_t target) {
    if (cur_m == 0) {
        v3_cap = 16;
        v3_arr = (int *)calloc(v3_cap, sizeof(int));
        ex_cap = 16;
        ex_arr = (int *)calloc(ex_cap, sizeof(int));
        if (!v3_arr || !ex_arr) abort();
        cur_m = 1;
        v3_arr[1] = 0;
    }
    if (target + 1 > v3_cap) {
        size_t nc = v3_cap * 2;
        if (nc < target + 1) nc = target + 1;
        int *t = (int *)realloc(v3_arr, nc * sizeof(int));
        if (!t) abort();
        v3_arr = t;
        v3_cap = nc;
    }
    if (target + 1 > ex_cap) {
        size_t nc = ex_cap * 2;
        if (nc < target + 1) nc = target + 1;
        int *t = (int *)realloc(ex_arr, nc * sizeof(int));
        if (!t) abort();
        for (size_t i = ex_cap; i < nc; i++) t[i] = 0;
        ex_arr = t;
        ex_cap = nc;
    }
    while (cur_m < target) {
        size_t k = cur_m;
        size_t ps[24];
        int es[24];
        int cnt = 0;
        size_t x = k;
        for (size_t p = 2; p * p <= x; p++) {
            if (x % p == 0) {
                int e = 0;
                while (x % p == 0) { x /= p; e++; }
                ps[cnt] = p; es[cnt] = e; cnt++;
            }
        }
        if (x > 1) { ps[cnt] = x; es[cnt] = 1; cnt++; }
        int divisible = 1;
        for (int i = 0; i < cnt; i++) {
            if (ex_arr[ps[i]] < es[i]) { divisible = 0; break; }
        }
        for (int i = 0; i < cnt; i++) {
            if (divisible) ex_arr[ps[i]] -= es[i];
            else ex_arr[ps[i]] += es[i];
        }
        cur_m++;
        v3_arr[cur_m] = ex_arr[3];
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    size_t m = (size_t)n * 3;
    if (m > cur_m) advance_to(m);
    return (seq_t)v3_arr[m];
}
