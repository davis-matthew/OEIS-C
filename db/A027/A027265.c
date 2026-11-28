/*
 * A027265  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A026519.
 * https://oeis.org/A027265
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A026519 triangle:
 *            T(0,0)=1; T(n,0)=T(n,2n)=1, T(n,1)=T(n,2n-1)=floor((n+1)/2);
 *            interior: n even T(n,k)=T(n-1,k-2)+T(n-1,k); n odd
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t maxlen = 2 * N + 2;
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) curr[j] = prev[j - 2] + prev[j];
            else curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        curr[1] = mid;
        curr[len - 2] = mid;
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k + 3 <= 2 * N; ++k) {
        sum += prev[k] * prev[k + 3];
    }
    mem_free(prev);
    mem_free(curr);
    return sum;
}
