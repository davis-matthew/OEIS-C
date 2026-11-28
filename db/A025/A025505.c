/*
 * A025505  Index of n-th 2 in A006928.
 * https://oeis.org/A025505
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-1 where k is the position of the n-th 2 in the
 *            Kolakoski sequence A000002 among positions k >= 3 (A006928(m) =
 *            A000002(m+1)); computed by generating the Kolakoski sequence
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A025505_kol = NULL;
static idx_t A025505_len = 0;

static void A025505_build(idx_t need) {
    unsigned char *s;
    idx_t len, j;
    if (A025505_kol != NULL && A025505_len >= need) return;
    s = (unsigned char *)malloc((size_t)(need + 8));
    s[0] = 0; s[1] = 1; s[2] = 2; s[3] = 2;
    len = 3;
    j = 3;
    while (len < need) {
        unsigned char v = (unsigned char)(3 - s[len]);
        unsigned char r = s[j];
        unsigned char t;
        for (t = 0; t < r; t++) s[++len] = v;
        j++;
    }
    free(A025505_kol);
    A025505_kol = s;
    A025505_len = len;
}

seq_t a(idx_t n) {
    idx_t need = 2 * n + 16;
    for (;;) {
        idx_t k, cnt = 0;
        A025505_build(need);
        for (k = 3; k <= A025505_len; k++) {
            if (A025505_kol[k] == 2) {
                cnt++;
                if (cnt == n) return (seq_t)(k - 1);
            }
        }
        need *= 2;
    }
}
