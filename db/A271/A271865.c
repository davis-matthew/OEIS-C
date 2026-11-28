/*
 * A271865  Recursive sequence based on the central polygonal numbers
 *          (A000124) and A004738.
 * https://oeis.org/A271865
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   simulate on the natural numbers 1,2,3,...; for s = 1,2,...,n,
 *            let k = A004738(s) and L = current term at position k, then
 *            reverse the order of the L terms at positions s+1..s+L; a(n) is
 *            the term at position n afterwards
 * Range:     u8 n <= 248, u16 n <= 1124, u32 n <= 1124, u64 n <= 1124,
 *            u128 n <= 1124, big any n
 * Validated: full, pass, 1124 terms through n = 1124 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t cap = (size_t)(2 * n + 64);
    seq_t *arr = mem_new(seq_t, cap);
    for (size_t i = 0; i < cap; i++) arr[i] = (seq_t)(i + 1);

    idx_t m = 1;
    for (idx_t s = 1; s <= n; s++) {
        while (m * m + m < s) m++;
        idx_t t = s - 1;
        idx_t d = (t >= m * m) ? (t - m * m) : (m * m - t);
        idx_t k = m + 1 - d;
        size_t len = (size_t)(long long)arr[k - 1];
        size_t lo = (size_t)s;
        size_t hi = lo + len;
        if (hi > cap) {
            size_t ncap = hi * 2 + 64;
            arr = mem_resize(seq_t, arr, ncap);
            for (size_t i = cap; i < ncap; i++) arr[i] = (seq_t)(i + 1);
            cap = ncap;
        }
        size_t i = lo, j = hi;
        while (i + 1 < j) {
            j--;
            seq_t tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
        }
    }
    seq_t res = arr[n - 1];
    mem_free(arr);
    return res;
}
