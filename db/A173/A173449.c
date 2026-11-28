/*
 * A173449  Partial sums of A006894.
 * https://oeis.org/A173449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A006894(i), where A006894(1) = 1, A006894(i)
 *            = A006894(i-1)*(A006894(i-1)+1)/2 + 1
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 7, u64 n <= 8, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A173449_cache = NULL;
static idx_t A173449_len = 0;
static seq_t *A173449_t = NULL;

seq_t a(idx_t n) {
    if (n < 1) return 0;

    if (n > A173449_len) {
        seq_t *ns = mem_resize(seq_t, A173449_cache, n);
        seq_t *nt = mem_resize(seq_t, A173449_t, n);
        A173449_cache = ns;
        A173449_t = nt;
        for (idx_t i = A173449_len + 1; i <= n; i++) {
            seq_t t;
            if (i == 1) {
                t = 1;
                A173449_cache[0] = 1;
            } else {
                seq_t prev = A173449_t[i - 2];
                if (prev % 2 == 0) t = (prev / 2) * (prev + 1) + 1;
                else t = prev * ((prev + 1) / 2) + 1;
                A173449_cache[i - 1] = A173449_cache[i - 2] + t;
            }
            A173449_t[i - 1] = t;
        }
        A173449_len = n;
    }
    return A173449_cache[n - 1];
}
