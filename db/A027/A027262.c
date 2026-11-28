/*
 * A027262  a(n) = self-convolution of row n of array T given by A026519.
 * https://oeis.org/A027262
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} T(n,k)*T(n,2*n-k), where T is A026519:
 *            T(0,0)=1; T(n,0)=T(n,2n)=1, T(n,1)=T(n,2n-1)=floor((n+1)/2); n
 *            even: T(n,k)=T(n-1,k-2)+T(n-1,k); n odd:
 *            T(n,k)=T(n-1,k-2)+T(n-1,k-1)+T(n-1,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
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
    size_t N = (size_t)n;
    size_t maxlen = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, maxlen + 1);
    seq_t *curr = mem_new(seq_t, maxlen + 1);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        size_t plen = 2 * i - 1;
        seq_t mid = (seq_t)((i + 1) / 2);
        for (size_t k = 0; k < len; ++k) {
            if (k == 0 || k == len - 1) { curr[k] = (seq_t)1; continue; }
            if (k == 1 || k == len - 2) { curr[k] = mid; continue; }
            seq_t v = prev[k - 2];
            if (i & 1) {
                if (k - 1 < plen) v += prev[k - 1];
            }
            if (k < plen) v += prev[k];
            curr[k] = v;
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= 2 * N; ++k) {
        sum += prev[k] * prev[2 * N - k];
    }
    mem_free(prev);
    mem_free(curr);
    return sum;
}
