/*
 * A023659  Convolution of odd numbers and A001950.
 * https://oeis.org/A023659
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} (2k-1)*A001950(n+1-k), A001950(m) = m +
 *            floor(m*phi)
 * Range:     u8 n <= 6, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u128.h"

static uint64_t A001950_val(uint64_t n) {
    unsigned __int128 m = (unsigned __int128)n;
    unsigned __int128 s = isqrt_u128(5 * m * m);
    uint64_t lower = (uint64_t)((m + s) / 2);
    return n + lower;
}

seq_t a(idx_t n) {
    uint64_t *b = (uint64_t *)malloc((size_t)(n + 1) * sizeof(uint64_t));
    if (!b) return 0;
    for (uint64_t i = 1; i <= n; i++) b[i] = A001950_val(i);
    seq_t sum = 0;
    for (uint64_t k = 1; k <= n; k++) {
        sum += (seq_t)b[n + 1 - k] * (seq_t)(2 * k - 1);
    }
    free(b);
    return sum;
}
