/*
 * A395562  Sum of roots r such that A001597(n) = r^m for some m > 1.
 * https://oeis.org/A395562
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum of all r >= 2 with s(n) = r^m for some m > 1 (a(1) =
 *            1), where s = A001597; found by binary search for s(n) then
 *            trying every exponent m
 * Range:     u8 n <= 254, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mobius_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mobius_i32.h"

static bool A001597_pow_le(uint64_t b, int k, uint64_t x) {
    uint64_t r = 1;
    for (int i = 0; i < k; i++) {
        if (r > x / b) return false;
        r *= b;
    }
    return true;
}

static uint64_t A001597_iroot(uint64_t x, int k) {
    int sh = 64 / k + 1;
    uint64_t lo = 1, hi = (sh >= 63) ? ((uint64_t)1 << 33) : ((uint64_t)1 << sh);
    if (x == 0) return 0;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (A001597_pow_le(mid, k, x)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static uint64_t A001597_count(uint64_t x) {
    long long c = 1;
    for (int k = 2; k < 64; k++) {
        uint64_t r = A001597_iroot(x, k);
        if (r < 2) break;
        c -= (long long)mobius_i32(k) * (long long)(r - 1);
    }
    return (uint64_t)c;
}

static uint64_t A001597_a(uint64_t n) {
    if (n <= 1) return 1;
    uint64_t lo = 1, hi = n * n;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A001597_count(mid) >= n) hi = mid;
        else lo = mid + 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    uint64_t x = A001597_a((uint64_t)n);
    if (x == 1) return (seq_t)1;
    uint64_t sum = 0;
    for (int k = 2; k < 64; k++) {
        uint64_t r = A001597_iroot(x, k);
        if (r < 2) break;
        uint64_t p = 1;
        for (int i = 0; i < k; i++) p *= r;
        if (p == x) sum += r;
    }
    return (seq_t)sum;
}
