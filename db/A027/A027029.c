/*
 * A027029  a(n) = T(n,2n-5), T given by A027023.
 * https://oeis.org/A027029
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,2n-5), where T is A027023's triangle:
 *            T(n,0)=T(n,1)=T(n,2n)=1, T(n,2)=1 for n>=2, and T(n,k) =
 *            T(n-1,k-3)+T(n-1,k-2)+T(n-1,k-1) for 3 <= k <= 2n-1 (recurrence
 *            applied from row 2 on, as in the reference code)
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 23, u64 n <= 43, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 748 terms through n = 750 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *cur  = mem_new(seq_t, maxlen);
    if (!prev || !cur) exit(EXIT_FAILURE);

    for (idx_t i = 0; i <= n; ++i) {
        size_t len = (size_t)(2 * i + 1);
        for (size_t k = 0; k < len; ++k) cur[k] = (seq_t)0;
        cur[0] = (seq_t)1;
        if (i >= 1) {
            cur[1] = (seq_t)1;
            cur[len - 1] = (seq_t)1;
        }
        if (i >= 2) {
            cur[2] = (seq_t)1;
            for (size_t k = 3; k + 2 <= len; ++k)
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t result = prev[2 * n - 5];
    mem_free(prev);
    mem_free(cur);
    return result;
}
