/*
 * A127913  Least k >= 0 such that A001597(n)+k is an even semiprime.
 * https://oeis.org/A127913
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least k >= 0 such that A001597(n)+k = 2*p with p prime;
 *            found by search
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   is_prime_u64, mobius_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mobius_i32.h"
#include "../utils/is_prime_u64.h"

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

static uint64_t A001597_val(uint64_t n) {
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
    uint64_t m = A001597_val((uint64_t)n);
    uint64_t k = 0;
    for (;; k++) {
        uint64_t t = m + k;
        if ((t & 1) == 0 && is_prime_u64(t / 2)) break;
    }
    return (seq_t)k;
}
