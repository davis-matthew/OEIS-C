/*
 * A283451  a(n) = Sum_{k=1..n} (-1)^k * A005185(k).
 * https://oeis.org/A283451
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = Sum_{k=1..n} (-1)^k * A005185(k), where A005185(1) =
 *            A005185(2) = 1, A005185(n) = A005185(n-A005185(n-1)) +
 *            A005185(n-A005185(n-2)) for n > 2
 * Range:     i8 n <= 192, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A283451_q = NULL;   /* Hofstadter Q values */
static seq_t *A283451_s = NULL;   /* partial alternating sums */
static idx_t A283451_len = 0;     /* arrays valid for indices 1..len-1 */

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (n >= A283451_len) {
        idx_t newlen = n + 1;
        seq_t *q = mem_new(seq_t, (size_t)newlen);
        seq_t *s = mem_new(seq_t, (size_t)newlen);
        if (q == NULL || s == NULL) return 0;
        idx_t start = 1;
        if (A283451_len > 1) {
            mem_copy(q, A283451_q, (size_t)A283451_len * sizeof(seq_t));
            mem_copy(s, A283451_s, (size_t)A283451_len * sizeof(seq_t));
            start = A283451_len;
        }
        if (A283451_q != NULL) mem_free(A283451_q);
        if (A283451_s != NULL) mem_free(A283451_s);
        for (idx_t i = start; i <= n; i++) {
            if (i <= 2) {
                q[i] = 1;
            } else {
                idx_t i1 = i - (idx_t)q[i - 1];
                idx_t i2 = i - (idx_t)q[i - 2];
                q[i] = q[i1] + q[i2];
            }
            if (i == 1) s[i] = -q[i];
            else if (i & 1) s[i] = s[i - 1] - q[i];
            else s[i] = s[i - 1] + q[i];
        }
        A283451_q = q;
        A283451_s = s;
        A283451_len = newlen;
    }
    return A283451_s[n];
}
