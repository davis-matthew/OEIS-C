/*
 * A342775  Positions of words in A342753 in which #0's = #1's.
 * https://oeis.org/A342775
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 1 with #0(w(k)) = #1(w(k)), where w(k) is the
 *            k-th word of A342753: w(k) = (k mod 3 == 0 ? "1" : "0") followed
 *            by w(c(k)), c(k) = (k-1)/3 if 3|k else (k-1) - (k-1)/3, and w(0)
 *            is empty. Computed by scanning words
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static int *A342775_diff = NULL;
static size_t A342775_dcap = 0, A342775_dsize = 0;
static idx_t *A342775_found = NULL;
static size_t A342775_fcap = 0, A342775_fsize = 0;

static void A342775_extend(void)
{
    if (A342775_diff == NULL) {
        A342775_dcap = 1024;
        A342775_diff = (int *)malloc(A342775_dcap * sizeof(int));
        A342775_fcap = 256;
        A342775_found = (idx_t *)malloc(A342775_fcap * sizeof(idx_t));
        if (!A342775_diff || !A342775_found) exit(EXIT_FAILURE);
        A342775_diff[0] = 0;
        A342775_dsize = 1;
    }
    if (A342775_dsize >= A342775_dcap) {
        A342775_dcap *= 2;
        int *t = (int *)realloc(A342775_diff, A342775_dcap * sizeof(int));
        if (!t) exit(EXIT_FAILURE);
        A342775_diff = t;
    }
    idx_t k = (idx_t)A342775_dsize;
    idx_t am = k - 1;
    idx_t tp = am / 3;
    idx_t child = (k % 3 == 0) ? tp : (am - tp);
    int d = ((k % 3 == 0) ? 1 : -1) + A342775_diff[child];
    A342775_diff[k] = d;
    A342775_dsize++;
    if (d == 0) {
        if (A342775_fsize >= A342775_fcap) {
            A342775_fcap *= 2;
            idx_t *t = (idx_t *)realloc(A342775_found, A342775_fcap * sizeof(idx_t));
            if (!t) exit(EXIT_FAILURE);
            A342775_found = t;
        }
        A342775_found[A342775_fsize++] = k;
    }
}

seq_t a(idx_t n)
{
    while (A342775_fsize < (size_t)n)
        A342775_extend();
    return (seq_t)A342775_found[n - 1];
}
