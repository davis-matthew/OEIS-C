/*
 * A025511  Least k>1 such that reverse complement of first n terms of A006928
 *          repeats beginning at k-th term.
 * https://oeis.org/A025511
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that terms k..k+n-1 of A006928 equal the
 *            reverse complement (reverse, then 1<->2) of its first n terms;
 *            computed by search over the Kolakoski sequence
 * Range:     u8 n <= 17, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A025511_k = NULL;
static idx_t A025511_len = 0, A025511_cap = 0, A025511_j = 0;

static void A025511_ext(idx_t need) {
    if (A025511_k == NULL) {
        A025511_cap = 1024;
        A025511_k = (unsigned char *)malloc((size_t)(A025511_cap + 1));
        A025511_k[0] = 0; A025511_k[1] = 1; A025511_k[2] = 2; A025511_k[3] = 2;
        A025511_len = 3; A025511_j = 3;
    }
    while (A025511_len < need) {
        unsigned char v = (unsigned char)(3 - A025511_k[A025511_len]);
        unsigned char r = A025511_k[A025511_j];
        unsigned char t;
        if (A025511_len + 3 > A025511_cap) {
            A025511_cap *= 2;
            A025511_k = (unsigned char *)realloc(A025511_k, (size_t)(A025511_cap + 1));
        }
        for (t = 0; t < r; t++) A025511_k[++A025511_len] = v;
        A025511_j++;
    }
}

/* A006928 term m (m>=1) */
static unsigned char A025511_t(idx_t m) {
    if (m == 1) return 1;
    return A025511_k[m + 1];
}

seq_t a(idx_t n) {
    idx_t k, i;
    unsigned char *p = (unsigned char *)malloc((size_t)(n + 1));
    seq_t res;
    A025511_ext(n + 2);
    for (i = 1; i <= n; i++) p[i] = (unsigned char)(3 - A025511_t(n + 1 - i));
    for (k = 2;; k++) {
        A025511_ext(k + n + 2);
        for (i = 1; i <= n; i++) {
            if (A025511_t(k + i - 1) != p[i]) break;
        }
        if (i > n) break;
    }
    free(p);
    res = (seq_t)k;
    return res;
}
