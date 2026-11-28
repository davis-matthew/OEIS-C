/*
 * A050378  Number of factorizations into members of A050376 by prime
 *          signature. A050377(A025487).
 * https://oeis.org/A050378
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A050377(A025487(n)) = Product_i f(e_i), where A025487(n)
 *            = Product_i prime(i)^e_i with e_1>=e_2>=...; f(0)=1, f(e) =
 *            Sum_{k=0..floor(e/2)} f(k) (multiplicative A050377). Terms of
 *            A025487 found by enumerating non-increasing exponent vectors
 *            below a log bound, then sorting
 * Range:     u8 n <= 816, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "../utils/mem.h"

#define A050378_FM 2048
#define A050378_NP 60

static seq_t *a378_f = NULL;
static double a378_lp[A050378_NP];
static bool a378_init = false;

static double *a378_key = NULL;
static seq_t *a378_val = NULL;
static size_t a378_cnt = 0, a378_cap = 0;
static double a378_L = 0.0;

static void a378_setup(void) {
    if (a378_init) return;
    a378_init = true;
    a378_f = mem_new(seq_t, A050378_FM);
    a378_f[0] = 1;
    for (int e = 1; e < A050378_FM; ++e) {
        seq_t s = 0;
        for (int k = 0; k <= e / 2; ++k) s += a378_f[k];
        a378_f[e] = s;
    }
    int found = 0;
    int c = 2;
    while (found < A050378_NP) {
        bool pr = true;
        for (int d = 2; d * d <= c; ++d)
            if (c % d == 0) { pr = false; break; }
        if (pr) a378_lp[found++] = log((double)c);
        ++c;
    }
}

static void a378_push(double k, seq_t v) {
    if (a378_cnt == a378_cap) {
        size_t nc = a378_cap ? a378_cap * 2 : 1024;
        if (a378_cap == 0) {
            a378_key = mem_new(double, nc);
            a378_val = mem_new(seq_t, nc);
        } else {
            a378_key = mem_resize(double, a378_key, nc);
            a378_val = mem_resize(seq_t, a378_val, nc);
        }
        a378_cap = nc;
    }
    a378_key[a378_cnt] = k;
    a378_val[a378_cnt] = v;
    ++a378_cnt;
}

static void a378_dfs(int i, int maxe, double v, seq_t prod) {
    a378_push(v, prod);
    if (i >= A050378_NP) return;
    for (int e = 1; e <= maxe && e < A050378_FM; ++e) {
        double nv = v + e * a378_lp[i];
        if (nv > a378_L) break;
        a378_dfs(i + 1, e, nv, prod * a378_f[e]);
    }
}

static void a378_swap(size_t i, size_t j) {
    double t = a378_key[i]; a378_key[i] = a378_key[j]; a378_key[j] = t;
    seq_t u = a378_val[i]; a378_val[i] = a378_val[j]; a378_val[j] = u;
}

static void a378_sift(size_t start, size_t n) {
    size_t root = start;
    while (2 * root + 1 < n) {
        size_t ch = 2 * root + 1;
        if (ch + 1 < n && a378_key[ch] < a378_key[ch + 1]) ++ch;
        if (a378_key[root] < a378_key[ch]) {
            a378_swap(root, ch);
            root = ch;
        } else return;
    }
}

static void a378_sort(void) {
    size_t n = a378_cnt;
    if (n < 2) return;
    for (size_t s = n / 2; s-- > 0;) a378_sift(s, n);
    for (size_t end = n - 1; end > 0; --end) {
        a378_swap(0, end);
        a378_sift(0, end);
    }
}

static void a378_build(double L) {
    if (a378_key) { mem_free(a378_key); a378_key = NULL; }
    if (a378_val) { mem_free(a378_val); a378_val = NULL; }
    a378_cnt = 0;
    a378_cap = 0;
    a378_L = L;
    a378_dfs(0, A050378_FM, 0.0, (seq_t)1);
    a378_sort();
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    a378_setup();
    if (a378_cnt == 0) a378_build(20.0);
    while ((idx_t)a378_cnt < n) a378_build(a378_L + 15.0);
    return a378_val[(size_t)(n - 1)];
}
