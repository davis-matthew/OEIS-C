/*
 * A025507  Least k such that the first k terms of A006928 contain n more 2's
 *          than 1's.
 * https://oeis.org/A025507
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that (#2's - #1's) among the first k terms
 *            of A006928 equals n; found by a linear scan of the Kolakoski
 *            sequence
 * Range:     u8 n <= 2, u16 n <= 52, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: full, pass, 86 terms through n = 86 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A006928_kol = NULL;
static idx_t A006928_kol_len = 0;

static void A006928_kol_build(idx_t need) {
    idx_t cap, len, j;
    unsigned char *s;
    if (A006928_kol != NULL && A006928_kol_len >= need) return;
    cap = need + 4;
    if (cap < 8) cap = 8;
    s = (unsigned char *)malloc((size_t)(cap + 1));
    s[0] = 0;
    s[1] = 1; s[2] = 2; s[3] = 2;
    len = 3;
    j = 3;
    while (len < need) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        unsigned char t;
        for (t = 0; t < r && len < cap; t++) {
            s[++len] = v;
        }
        j++;
    }
    free(A006928_kol);
    A006928_kol = s;
    A006928_kol_len = len;
}

#define A025507_MAXN 65536
static idx_t A025507_first[A025507_MAXN];
static idx_t A025507_scanned = 0;
static long long A025507_diff = 0;

seq_t a(idx_t n) {
    if (n == 0 || n >= A025507_MAXN) return (seq_t)0;
    while (A025507_first[n] == 0) {
        idx_t k = A025507_scanned + 1;
        int v;
        if (k == 1) {
            v = 1;
        } else {
            if (A006928_kol == NULL || A006928_kol_len < k + 1)
                A006928_kol_build(2 * (k + 1) + 16);
            v = A006928_kol[k + 1];
        }
        if (v == 2) A025507_diff++; else A025507_diff--;
        A025507_scanned = k;
        if (A025507_diff > 0 && (idx_t)A025507_diff < A025507_MAXN &&
            A025507_first[(idx_t)A025507_diff] == 0)
            A025507_first[(idx_t)A025507_diff] = k;
    }
    return (seq_t)A025507_first[n];
}
