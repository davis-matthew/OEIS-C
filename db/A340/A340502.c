/*
 * A340502  Number of zeros in row n of triangle A249223.
 * https://oeis.org/A340502
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of k in 1..floor((sqrt(8n+1)-1)/2) with T(n,k) =
 *            0, where T(n,k) = Sum_{j=1..k} (-1)^(j+1)*[j(j+1)/2 <= n and j
 *            divides n-j(j+1)/2] (A249223)
 * Range:     u8 n <= 512, u16 n <= 512, u32 n <= 512, u64 n <= 512,
 *            u128 n <= 512, big any n
 * Validated: full, pass, 512 terms through n = 512 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long s = 0;
    uint64_t cnt = 0;
    for (uint64_t j = 1;; j++) {
        uint64_t st = j * (j + 1) / 2;
        if (st > (uint64_t)n) break;
        if (((uint64_t)n - st) % j == 0) {
            if (j & 1) s++; else s--;
        }
        if (s == 0) cnt++;
    }
    return (seq_t)cnt;
}
