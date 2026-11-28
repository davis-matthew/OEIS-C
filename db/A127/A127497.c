/*
 * A127497  Main diagonal of triangle A127496: a(n) = A127496(n,n) for n>=0.
 * https://oeis.org/A127497
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A127496(n,n); row 0 = [1], row k+1 = partial sums of row
 *            k followed by its last partial sum repeated k+1 more times; a(n)
 *            is entry n of row n (only the first n+1 entries of each row are
 *            kept)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 34, u128 n <= 66,
 *            big any n
 * Validated: full, pass, 1041 terms through n = 1040 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t cap = n + 1;
    seq_t *arr = mem_new(seq_t, (size_t)cap);
    arr[0] = (seq_t)1;
    idx_t len = 1;
    for (idx_t k = 0; k < n; ++k) {
        seq_t sum = 0;
        for (idx_t i = 0; i < len; ++i) {
            sum += arr[i];
            arr[i] = sum;
        }
        idx_t newlen = len + k + 1;
        if (newlen > cap) newlen = cap;
        for (idx_t i = len; i < newlen; ++i) {
            arr[i] = sum;
        }
        len = newlen;
    }
    seq_t result = arr[n];
    mem_free(arr);
    return result;
}
