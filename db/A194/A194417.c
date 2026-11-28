/*
 * A194417  (A194416)/3.
 * https://oeis.org/A194417
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A194416(n)/3, where A194416 lists m with Sum_{k=1..m}
 *            ({1/3+k*sqrt(3)} - {k*sqrt(3)}) = 0; computed by incremental
 *            search
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static inline uint64_t A194416_isqrt_u64(uint64_t n)
{
    uint64_t low = 0, high = (n >> 1) + 1;
    while (low < high) {
        uint64_t mid = (low + high + 1) >> 1;
        if (mid > 0 && mid > n / mid)
            high = mid - 1;
        else
            low = mid;
    }
    return low;
}

seq_t a(idx_t n)
{
    static seq_t *terms = NULL;
    static size_t term_count = 0;
    static size_t capacity = 0;
    static uint64_t last_m = 0;
    static uint64_t last_A = 0;

    while (term_count < (size_t)n) {
        ++last_m;
        uint64_t m = last_m;
        uint64_t a_k = A194416_isqrt_u64(3 * m * m);
        uint64_t c_k = A194416_isqrt_u64(27 * m * m);

        if (c_k - 3 * a_k <= 1)
            ++last_A;

        if (m % 3 == 0 && last_A == (2 * m) / 3) {
            if (term_count + 1 > capacity) {
                size_t new_cap = capacity > 0 ? capacity << 1 : 8;
                terms = mem_resize(seq_t, terms, new_cap);
                capacity = new_cap;
            }
            terms[term_count++] = (seq_t)(m / 3);
        }
    }

    return terms[(size_t)n - 1];
}
