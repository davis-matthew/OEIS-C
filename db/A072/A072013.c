/*
 * A072013  Numbers k such that A072012(k) = k.
 * https://oeis.org/A072013
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A072012(k) = k, where A072012(k) =
 *            A072010(A072010(k)); found by a linear search over k, with a
 *            cached resume point
 * Range:     u8 n <= 79, u16 n <= 5857, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A072013_swap(uint64_t m) {
    uint64_t result = 1;
    while (m > 0 && m % 2 == 0) {
        m /= 2;
        result *= 2;
    }
    uint64_t p;
    for (p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            uint64_t t = (p % 4 == 1) ? p + 2 : p - 2;
            while (m % p == 0) {
                m /= p;
                result *= t;
            }
        }
    }
    if (m > 1) {
        uint64_t t = (m % 4 == 1) ? m + 2 : m - 2;
        result *= t;
    }
    return result;
}

seq_t a(idx_t n) {
    static uint64_t last_n = 0;
    static uint64_t last_k = 0;
    uint64_t cnt, k;
    if (last_n != 0 && (uint64_t)n >= last_n) {
        cnt = last_n;
        k = last_k;
    } else {
        cnt = 1;
        k = 1; /* 1 is the first term */
    }
    while (cnt < (uint64_t)n) {
        k++;
        if (A072013_swap(A072013_swap(k)) == k)
            cnt++;
    }
    last_n = cnt;
    last_k = k;
    return (seq_t)k;
}
