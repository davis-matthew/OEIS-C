/*
 * A166093  a(n) gives the least i, for which A166085(i) = 2n.
 * https://oeis.org/A166093
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least i with A166085(i) = 2n; found by a linear search
 *            over i, computing A166085 directly
 * Range:     u8 n <= 29, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A166093_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    int result = 1;
    while (a != 0) {
        while ((a & 1ULL) == 0ULL) {
            a >>= 1ULL;
            uint64_t m8 = n & 7ULL;
            if (m8 == 3ULL || m8 == 5ULL) result = -result;
        }
        uint64_t t = a;
        a = n;
        n = t;
        if ((a & 3ULL) == 3ULL && (n & 3ULL) == 3ULL) result = -result;
        a %= n;
    }
    return (n == 1ULL) ? result : 0;
}

static uint64_t A166093_A166085(uint64_t i) {
    uint64_t k = 4ULL * i + 1ULL;
    int sum = 0;
    uint64_t zeros = 0;
    for (uint64_t j = 1ULL; j < k; ++j) {
        sum += A166093_jacobi(j, k);
        if (sum == 0) ++zeros;
    }
    return zeros;
}

seq_t a(idx_t n) {
    uint64_t target = 2ULL * (uint64_t)n;
    for (uint64_t i = 0;; ++i) {
        if (A166093_A166085(i) == target) return (seq_t)i;
    }
}
