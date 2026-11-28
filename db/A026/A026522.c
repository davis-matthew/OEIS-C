/*
 * A026522  a(n) = T(n, n-2), where T is given by A026519. Also number of
 *          integer strings s(0), ..., s(n), counted by T, such that s(n) = 2.
 * https://oeis.org/A026522
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026519(n, n-2), where A026519 is the triangle T(n,k)
 *            with T(0,0)=1; T(n,0)=T(n,2n)=1,
 *            T(n,1)=T(n,2n-1)=floor((n+1)/2); T(n,k)=T(n-1,k-2)+T(n-1,k) for
 *            n even and T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) for n odd
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 2) return (seq_t)1;
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
        size_t len = 2 * i + 1;
        for (size_t j = 2; j + 3 <= len; ++j) {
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
    seq_t result = prev[(size_t)(n - 2)];
    mem_free(prev);
    mem_free(curr);
    return result;
}
