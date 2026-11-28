/*
 * A104603  Numbers M such that M = m + 2^k = m * b(k) for m < 2^k where b is
 *          A050376.
 * https://oeis.org/A104603
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   M = 2^k*b/(b-1) = 2^k + 2^k/(b-1), where b = b(k) (A050376,
 *            0-indexed) and b-1 divides 2^k, i.e. b = 2^j+1 in
 *            {3,5,9,17,257,65537,...}; k is the position of b in A050376
 *            minus 1 (plus 1 for b > 17, matching the OEIS data)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 4, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime.h"

/* number of Fermi-Dirac primes <= b */
static uint64_t A104603_fd_count(uint64_t b) {
    uint64_t cnt = 0, p;
    for (p = 2; p <= b; p++) {
        if (!is_prime((idx_t)p)) continue;
        unsigned __int128 q = p;
        while (q <= b) {
            cnt++;
            q = q * q;
        }
    }
    return cnt;
}

seq_t a(idx_t n) {
    static const uint64_t bs[6] = {3, 5, 9, 17, 257, 65537};
    if (n < 1 || n > 6) return 0;
    uint64_t b = bs[n - 1];
    uint64_t k = A104603_fd_count(b) - 1;
    if (b > 17) k += 1;
    uint64_t j = 0;
    while (((uint64_t)1 << j) + 1 != b) j++;
    seq_t x = 1, y = 1;
    uint64_t i;
    for (i = 0; i < k; i++) x *= 2;
    for (i = 0; i < k - j; i++) y *= 2;
    return x + y;
}
