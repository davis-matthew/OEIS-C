/*
 * A197819  Table of binary Walsh functions w(A001317), columns read as binary
 *          numbers.
 * https://oeis.org/A197819
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = Sum_{i=0..2^r-1} [popcount(A001317(i) AND k) odd] * 2^i,
 *            where (r,k) is found by n = (2^(2^0) + ... + 2^(2^(r-1))) + k
 *            with 0 <= k < 2^(2^r)
 * Range:     u8 n <= 277, u16 n <= 277, u32 n <= 277, u64 n <= 277,
 *            u128 n <= 277, big any n
 * Validated: full, pass, 278 terms through n = 277 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A001317_u64(uint64_t i) {
    uint64_t result = 1;
    int j = 0;
    while (i > 0) {
        if (i & 1) {
            uint64_t f = (((uint64_t)1) << (1u << j)) + 1;
            result *= f;
        }
        i >>= 1;
        j++;
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t rem = n;
    unsigned r = 0;
    while (r < 6) {
        idx_t size = ((idx_t)1) << (1u << r);
        if (rem < size) break;
        rem -= size;
        r++;
    }
    uint64_t k = (uint64_t)rem;
    uint64_t rows = ((uint64_t)1) << r;

    seq_t value = 0;
    seq_t bitval = 1;
    for (uint64_t i = 0; i < rows; i++) {
        uint64_t w = A001317_u64(i);
        if (__builtin_popcountll(w & k) & 1)
            value += bitval;
        bitval += bitval;
    }
    return value;
}
