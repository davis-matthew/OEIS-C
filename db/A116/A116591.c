/*
 * A116591  a(n) = b(n+2) + b(n) with a(0) = 1, where b(n) = A005229(n) for
 *          n>2.
 * https://oeis.org/A116591
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = b(n+2) + b(n) for n>=1, a(0) = 1, where b = A005229: b(1)
 *            = b(2) = 1, b(n) = b(b(n-2)) + b(n - b(n-2))
 * Range:     u8 n <= 183, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A116591_cache = 0;
static idx_t A116591_len = 0;

static uint64_t A116591_b(idx_t n)
{
    if (n <= 2) return 1;
    if (n >= A116591_len) {
        idx_t new_len = n + 1;
        if (new_len < 2 * A116591_len) new_len = 2 * A116591_len;
        uint64_t *p = (uint64_t *)realloc(A116591_cache, (size_t)new_len * sizeof(uint64_t));
        if (!p) return 0;
        A116591_cache = p;
        idx_t start = A116591_len;
        if (start < 3) {
            A116591_cache[0] = 0;
            A116591_cache[1] = 1;
            A116591_cache[2] = 1;
            start = 3;
        }
        for (idx_t k = start; k < new_len; k++) {
            uint64_t t = A116591_cache[k - 2];
            A116591_cache[k] = A116591_cache[t] + A116591_cache[k - t];
        }
        A116591_len = new_len;
    }
    return A116591_cache[n];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    uint64_t hi = A116591_b(n + 2);
    uint64_t lo = A116591_b(n);
    return (seq_t)(hi + lo);
}
