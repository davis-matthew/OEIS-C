/*
 * A024610  Position of n^2 in A003136.
 * https://oeis.org/A024610
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = number of Loeschian numbers (x^2+xy+y^2, including 0) <=
 *            n^2; computed by sieve marking
 * Range:     u8 n <= 30, u16 n <= 588, u32 n <= 8704, u64 n <= 8588,
 *            u128 n <= 8721, big n <= 8635
 * Validated: full, timeout, 8636 terms through n = 8635 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n * (uint64_t)n;
    size_t bytes = (size_t)(N / 8 + 1);
    unsigned char *bits = (unsigned char *)calloc(bytes, 1);
    if (!bits) return 0;
    for (uint64_t x = 0; x * x * 3 <= N * 1 + 3 * 0 || x * x <= N; x++) {
        if (3 * x * x > N) break;
        for (uint64_t y = x; ; y++) {
            uint64_t v = x * x + x * y + y * y;
            if (v > N) break;
            bits[v >> 3] |= (unsigned char)(1u << (v & 7));
        }
    }
    uint64_t count = 0;
    for (uint64_t v = 0; v <= N; v++) {
        if (bits[v >> 3] & (1u << (v & 7))) count++;
    }
    free(bits);
    return (seq_t)count;
}
