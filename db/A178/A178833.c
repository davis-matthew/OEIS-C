/*
 * A178833  Partial sums of "Half-Catalan numbers" A000992.
 * https://oeis.org/A178833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=1..n} A000992(i), where A000992(1) = 1 and
 *            A000992(k) = Sum_{j=1..floor(k/2)} A000992(j)*A000992(k-j) for k
 *            >= 2
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A178833_h = NULL;
static seq_t *A178833_s = NULL;
static idx_t A178833_cap = 0;
static idx_t A178833_done = 0;

seq_t a(idx_t n) {
    if (n < 1) return 0;

    if (A178833_h == NULL || n > A178833_cap) {
        idx_t nc = n * 2;
        seq_t *nh = mem_new(seq_t, nc + 1);
        seq_t *ns = mem_new(seq_t, nc + 1);
        if (nh == NULL || ns == NULL) return 0;
        if (A178833_h != NULL && A178833_s != NULL) {
            for (idx_t i = 0; i <= A178833_done; i++) {
                nh[i] = A178833_h[i];
                ns[i] = A178833_s[i];
            }
            mem_free(A178833_h);
            mem_free(A178833_s);
        } else {
            nh[0] = 0;
            ns[0] = 0;
            A178833_done = 0;
        }
        A178833_h = nh;
        A178833_s = ns;
        A178833_cap = nc;
    }

    for (idx_t k = A178833_done + 1; k <= n; k++) {
        seq_t v;
        if (k == 1) {
            v = 1;
        } else {
            v = 0;
            idx_t half = k / 2;
            for (idx_t j = 1; j <= half; j++) {
                v = v + A178833_h[j] * A178833_h[k - j];
            }
        }
        A178833_h[k] = v;
        A178833_s[k] = A178833_s[k - 1] + v;
        A178833_done = k;
    }
    return A178833_s[n];
}
