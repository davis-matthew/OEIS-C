/*
 * A086070  Where records in A086068 occur.
 * https://oeis.org/A086070
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, fini, full
 * Formula:   a(n) = index k of the n-th strict record of A086068(k), k >= 1
 *            (A086068(k) = min{m: A086066(m) = k}); computed by scanning k =
 *            1..1023
 * Range:     u8 n <= 30, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A086068_val(unsigned mask)
{
    uint64_t result = 0;
    int first = -1;
    int d;
    if (mask == 1u) {
        return 0;
    }
    if (mask & 1u) {
        for (d = 1; d <= 9; d++) {
            if (mask & (1u << d)) { first = d; break; }
        }
        if (first < 0) return 0;
        result = (uint64_t)first * 10;
        for (d = first + 1; d <= 9; d++) {
            if (mask & (1u << d)) {
                result = result * 10 + (uint64_t)d;
            }
        }
        return result;
    }
    for (d = 1; d <= 9; d++) {
        if (mask & (1u << d)) {
            result = result * 10 + (uint64_t)d;
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    long long best = -1;
    idx_t count = 0;
    unsigned k;
    for (k = 1; k <= 1023; k++) {
        long long v = (long long)A086068_val(k);
        if (v > best) {
            best = v;
            count++;
            if (count == n) {
                return (seq_t)k;
            }
        }
    }
    return (seq_t)0;
}
