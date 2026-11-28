/*
 * A043359  Duplicate of A023732.
 * https://oeis.org/A043359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th number with exactly three 2's in base 5 (digit-count
 *            unranking, no search)
 * Range:     i8 n <= 1, i16 n <= 15, i32 n <= 15, i64 n <= 15, i128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

/* number of base-5 strings of length pos with exactly k digits equal to 2 */
static seq_t A043359_g(int pos, int k)
{
    if (k < 0 || k > pos) return 0;
    seq_t c = 1;
    for (int i = 1; i <= k; i++)
        c = c * (seq_t)(pos - k + i) / i;
    for (int i = 0; i < pos - k; i++)
        c *= 4;
    return c;
}

seq_t a(idx_t n)
{
    int L = 3;
    seq_t r = (seq_t)n;
    while (A043359_g(L, 3) < r) L++;
    int k = 3;
    seq_t res = 0;
    for (int pos = L - 1; pos >= 0; pos--) {
        int d;
        for (d = 0; d < 5; d++) {
            seq_t cnt = (d == 2) ? A043359_g(pos, k - 1) : A043359_g(pos, k);
            if (r <= cnt) break;
            r -= cnt;
        }
        if (d == 2) k--;
        res = res * 5 + d;
    }
    return res;
}
