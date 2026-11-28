/*
 * A022467  Number of 2's in n-th term of A007651.
 * https://oeis.org/A022467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 2's in A007651(n). A007651(n) is the digit
 *            reversal of Conway's look-and-say term A005150(n), so the code
 *            counts the 2's in A005150(n). It splits each string into
 *            non-interacting parts and memoizes the count of 2's for (part,
 *            remaining days), so it never builds the full string
 * Range:     u8 n <= 23, u16 n <= 44, u32 n <= 86, u64 n <= 169,
 *            u128 n <= 337, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A022467_CAP 48
#define A022467_LOOK 120

/* one look-and-say step (count then digit); returns output length */
static int A022467_ev(const char *s, int len, char *out) {
    int m = 0, j = 0;
    while (j < len) {
        char d = s[j];
        int run = 1;
        while (j + run < len && s[j + run] == d) run++;
        char tmp[24];
        int tl = 0, c = run;
        while (c > 0) { tmp[tl++] = (char)(c % 10); c /= 10; }
        for (int k = tl - 1; k >= 0; k--) out[m++] = tmp[k];
        out[m++] = d;
        j += run;
    }
    return m;
}

/* checks that the first digit of ev^j(R) differs from e for j = 1..steps
   (the last digit of the left part never changes in look-and-say) */
static bool A022467_safe(const char *R, int rlen, char e, int steps) {
    char X[A022467_CAP + 4], Y[2 * A022467_CAP + 64];
    int xl = rlen < A022467_CAP ? rlen : A022467_CAP;
    bool exact = rlen <= A022467_CAP;
    memcpy(X, R, (size_t)xl);
    for (int j = 1; j <= steps; j++) {
        int yl = A022467_ev(X, xl, Y);
        if (!exact) {
            /* drop the encoding of the last (possibly truncated) run */
            int p = xl - 1;
            while (p > 0 && X[p - 1] == X[xl - 1]) p--;
            int run = xl - p, dl = 1;
            while (run > 0) { dl++; run /= 10; }
            yl -= dl;
            if (yl <= 0) return false;
        }
        if (yl > A022467_CAP) { yl = A022467_CAP; exact = false; }
        memcpy(X, Y, (size_t)yl);
        xl = yl;
        if (X[0] == e) return false;
    }
    return true;
}

/* memo table */
static char **A022467_ks = NULL;
static int *A022467_kl = NULL;
static int *A022467_kk = NULL;
static seq_t *A022467_vals = NULL;
static size_t A022467_cap = 0, A022467_cnt = 0;

static size_t A022467_hash(const char *s, int len, int k) {
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < len; i++) { h ^= (uint64_t)(unsigned char)s[i]; h *= 1099511628211ULL; }
    h ^= (uint64_t)(unsigned)k + 0x9e3779b97f4a7c15ULL;
    h *= 1099511628211ULL;
    h ^= (uint64_t)(unsigned)len;
    h *= 1099511628211ULL;
    return (size_t)(h ^ (h >> 29));
}

static long A022467_find(const char *s, int len, int k) {
    if (A022467_cap == 0) return -1;
    size_t i = A022467_hash(s, len, k) & (A022467_cap - 1);
    while (A022467_ks[i]) {
        if (A022467_kl[i] == len && A022467_kk[i] == k &&
            memcmp(A022467_ks[i], s, (size_t)len) == 0) return (long)i;
        i = (i + 1) & (A022467_cap - 1);
    }
    return -1;
}

static void A022467_put_raw(char *key, int len, int k, seq_t v) {
    size_t i = A022467_hash(key, len, k) & (A022467_cap - 1);
    while (A022467_ks[i]) i = (i + 1) & (A022467_cap - 1);
    A022467_ks[i] = key; A022467_kl[i] = len; A022467_kk[i] = k; A022467_vals[i] = v;
    A022467_cnt++;
}

static void A022467_insert(const char *s, int len, int k, seq_t v) {
    if (2 * (A022467_cnt + 1) > A022467_cap) {
        size_t oc = A022467_cap;
        char **oks = A022467_ks; int *okl = A022467_kl; int *okk = A022467_kk;
        seq_t *ov = A022467_vals;
        A022467_cap = oc ? oc * 2 : 1024;
        A022467_ks = (char **)calloc(A022467_cap, sizeof(char *));
        A022467_kl = (int *)calloc(A022467_cap, sizeof(int));
        A022467_kk = (int *)calloc(A022467_cap, sizeof(int));
        A022467_vals = mem_new(seq_t, A022467_cap);
        A022467_cnt = 0;
        for (size_t i = 0; i < oc; i++)
            if (oks[i]) A022467_put_raw(oks[i], okl[i], okk[i], ov[i]);
        if (oc) { free(oks); free(okl); free(okk); mem_free(ov); }
    }
    char *key = (char *)malloc((size_t)len + 1);
    memcpy(key, s, (size_t)len);
    A022467_put_raw(key, len, k, v);
}

/* number of 2's in ev^k(s) */
static seq_t A022467_count(const char *s, int len, int k) {
    seq_t v = 0;
    if (k == 0) {
        for (int i = 0; i < len; i++) if (s[i] == 2) v += 1;
        return v;
    }
    long f = A022467_find(s, len, k);
    if (f >= 0) return A022467_vals[f];
    char *t = (char *)malloc((size_t)(2 * len + 4));
    int tl = A022467_ev(s, len, t);
    int r = k - 1;
    if (r == 0) {
        for (int i = 0; i < tl; i++) if (t[i] == 2) v += 1;
    } else {
        int steps = r - 1 < A022467_LOOK ? r - 1 : A022467_LOOK;
        int start = 0;
        for (int i = 1; i < tl; i++) {
            if (t[i] != t[i - 1] && A022467_safe(t + i, tl - i, t[i - 1], steps)) {
                v += A022467_count(t + start, i - start, r);
                start = i;
            }
        }
        v += A022467_count(t + start, tl - start, r);
    }
    free(t);
    A022467_insert(s, len, k, v);
    return v;
}

seq_t a(idx_t n) {
    char one[1];
    one[0] = 1;
    return A022467_count(one, 1, (int)(n - 1));
}
