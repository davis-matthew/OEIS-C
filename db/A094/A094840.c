/*
 * A094840  a(1) = 1; for n > 1, a(n) = curling number of (b(1),...,b(n-1)),
 *          where b() = Linus sequence A006345.
 * https://oeis.org/A094840
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n) = curling number of (b(1..n-1)), b = A006345
 *            (computed directly via Z-function on the reversed prefix)
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A6345_seq = NULL;
static idx_t A6345_len = 0, A6345_cap = 0;
static long long *A6345_z = NULL;
static unsigned char *A6345_r = NULL;
static idx_t A6345_zcap = 0;

static idx_t A6345_longest(idx_t m, unsigned char c) {
    idx_t L = m + 1, i, best = 0;
    long long l = 0, r = 0;
    A6345_r[0] = c;
    for (i = 1; i < L; i++) A6345_r[i] = A6345_seq[m - i];
    A6345_z[0] = (long long)L;
    for (i = 1; i < L; i++) {
        long long zi = 0;
        if ((long long)i < r) {
            zi = r - (long long)i;
            if (A6345_z[i - l] < zi) zi = A6345_z[i - l];
        }
        while ((idx_t)(i + zi) < L && A6345_r[zi] == A6345_r[i + zi]) zi++;
        A6345_z[i] = zi;
        if ((long long)i + zi > r) { l = (long long)i; r = (long long)i + zi; }
        if (2 * i <= L && (idx_t)zi >= i) best = i;
    }
    return best;
}

static unsigned char A006345_a(idx_t n) {
    if (n > A6345_len) {
        if (n > A6345_cap) {
            idx_t nc = A6345_cap ? A6345_cap : 64;
            while (nc < n) nc *= 2;
            A6345_seq = (unsigned char *)realloc(A6345_seq, nc);
            A6345_cap = nc;
        }
        if (n + 1 > A6345_zcap) {
            idx_t nc = A6345_cap + 1;
            A6345_z = (long long *)realloc(A6345_z, nc * sizeof(long long));
            A6345_r = (unsigned char *)realloc(A6345_r, nc);
            A6345_zcap = nc;
        }
        if (A6345_len == 0) { A6345_seq[0] = 1; A6345_len = 1; }
        while (A6345_len < n) {
            idx_t l1 = A6345_longest(A6345_len, 1);
            idx_t l2 = A6345_longest(A6345_len, 2);
            A6345_seq[A6345_len] = (l1 <= l2) ? 1 : 2;
            A6345_len++;
        }
    }
    return A6345_seq[n - 1];
}

static idx_t *cur_res = NULL;
static idx_t cur_done = 0, cur_cap = 0;

seq_t a(idx_t n) {
    if (n > cur_done) {
        if (n + 1 > cur_cap) {
            idx_t nc = cur_cap ? cur_cap : 64;
            while (nc < n + 1) nc *= 2;
            cur_res = (idx_t *)realloc(cur_res, nc * sizeof(idx_t));
            cur_cap = nc;
        }
        A006345_a(n);
        unsigned char *rv = (unsigned char *)malloc(n + 1);
        long long *z = (long long *)malloc((n + 1) * sizeof(long long));
        while (cur_done < n) {
            idx_t m = cur_done + 1;
            if (m == 1) {
                cur_res[m] = 1;
            } else {
                idx_t L = m - 1, i;
                long long l = 0, r = 0;
                idx_t best = 1;
                for (i = 0; i < L; i++) rv[i] = A006345_a(L - i);
                z[0] = (long long)L;
                for (i = 1; i < L; i++) {
                    long long zi = 0;
                    if ((long long)i < r) {
                        zi = r - (long long)i;
                        if (z[i - l] < zi) zi = z[i - l];
                    }
                    while ((idx_t)(i + zi) < L && rv[zi] == rv[i + zi]) zi++;
                    z[i] = zi;
                    if ((long long)i + zi > r) { l = (long long)i; r = (long long)i + zi; }
                    idx_t k = 1 + (idx_t)zi / i;
                    if (k > best) best = k;
                }
                cur_res[m] = best;
            }
            cur_done = m;
        }
        free(rv);
        free(z);
    }
    return (seq_t)cur_res[n];
}
