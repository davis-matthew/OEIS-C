/*
 * A241944  Row sums of triangle A027420.
 * https://oeis.org/A241944
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A027420(n,k), where A027420(n,k) = number of
 *            distinct products i*j with min(k,n-k) <= i,j <= max(k,n-k);
 *            computed by brute force
 * Range:     u8 n <= 10, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t sz = (size_t)(n * n) + 1;
    unsigned char *seen = (unsigned char *)calloc(sz, 1);
    seq_t total = 0;
    for (idx_t j = 0; j <= n; ++j) {
        idx_t o = n - j;
        idx_t l = (j < o) ? j : o;
        idx_t r = (j < o) ? o : j;
        memset(seen, 0, (size_t)(r * r) + 1);
        unsigned long long cnt = 0;
        for (idx_t p = l; p <= r; ++p) {
            for (idx_t q = p; q <= r; ++q) {
                idx_t pr = p * q;
                if (!seen[pr]) {
                    seen[pr] = 1;
                    ++cnt;
                }
            }
        }
        total += (seq_t)cnt;
    }
    free(seen);
    return total;
}
