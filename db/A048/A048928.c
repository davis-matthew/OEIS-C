/*
 * A048928  Duplicate of A003328.
 * https://oeis.org/A048928
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th number that is a sum of 5 positive cubes (A003328);
 *            computed by a sieve/DP over sums of exactly k cubes, k = 1..5
 * Range:     i8 n <= 23, i16 n <= 23, i32 n <= 23, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A003328_terms = NULL;
static size_t A003328_cnt = 0;
static size_t A003328_lim = 0;

static void A003328_build(size_t L) {
    unsigned char *cur = (unsigned char *)calloc(L + 1, 1);
    unsigned char *nxt = (unsigned char *)calloc(L + 1, 1);
    size_t s, c, i;
    int k;
    cur[0] = 1;
    for (k = 1; k <= 5; k++) {
        memset(nxt, 0, L + 1);
        for (s = 0; s <= L; s++) {
            if (!cur[s]) continue;
            for (c = 1; s + c * c * c <= L; c++) nxt[s + c * c * c] = 1;
        }
        { unsigned char *t = cur; cur = nxt; nxt = t; }
    }
    free(A003328_terms);
    A003328_cnt = 0;
    for (i = 0; i <= L; i++) if (cur[i]) A003328_cnt++;
    A003328_terms = (uint64_t *)malloc((A003328_cnt + 1) * sizeof(uint64_t));
    A003328_cnt = 0;
    for (i = 0; i <= L; i++) if (cur[i]) A003328_terms[A003328_cnt++] = (uint64_t)i;
    free(cur);
    free(nxt);
    A003328_lim = L;
}

static seq_t A003328_a(idx_t n) {
    if (n < 1) return 0;
    while (A003328_terms == NULL || (idx_t)A003328_cnt < n) {
        size_t L = A003328_lim ? A003328_lim * 2 : 4096;
        A003328_build(L);
    }
    return (seq_t)A003328_terms[n - 1];
}

seq_t a(idx_t n) {
    return A003328_a(n);
}
