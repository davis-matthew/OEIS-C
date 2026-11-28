/*
 * A026530  a(n) = T(n, floor(n/2)), T given by A026519.
 * https://oeis.org/A026530
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n, floor(n/2)), where T is the triangle A026519:
 *            T(0,0)=1; T(n,0)=T(n,2n)=1, T(n,1)=T(n,2n-1)=floor((n+1)/2);
 *            T(n,k)=T(n-1,k-2)+T(n-1,k) for n even,
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for n odd
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 33, u64 n <= 63, u128 n <= 124,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    size_t maxlen = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[1] = mid;
        curr[len - 2] = mid;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) curr[j] = prev[j - 2] + prev[j];
            else curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t result = prev[N / 2];
    mem_free(prev);
    mem_free(curr);
    return result;
}
