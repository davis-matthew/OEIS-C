/*
 * A026531  a(n) = T(n,0) + T(n,1) + ... + T(n,n), T given by A026519.
 * https://oeis.org/A026531
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=0..n} T(n,j), where T is A026519: T(0,0)=1;
 *            T(n,0)=T(n,2n)=1, T(n,1)=T(n,2n-1)=floor((n+1)/2); for
 *            2<=k<=2n-2: T(n,k)=T(n-1,k-2)+T(n-1,k) if n even,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) if n odd
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 25, u64 n <= 50, u128 n <= 99,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    if (!prev || !curr) {
        mem_free(prev);
        mem_free(curr);
        return (seq_t)0;
    }
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
        size_t len = 2 * i + 1;
        for (size_t j = 2; j + 2 <= len; ++j) {
            if ((i & 1) == 0) {
                curr[j] = prev[j - 2] + prev[j];
            } else {
                curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
            }
        }
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        curr[1] = mid;
        curr[len - 2] = mid;
        seq_t *tmp = prev;
        prev = curr;
        curr = tmp;
    }
    seq_t sum = (seq_t)0;
    for (size_t j = 0; j <= (size_t)n; ++j) sum += prev[j];
    mem_free(prev);
    mem_free(curr);
    return sum;
}
