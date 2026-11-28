/*
 * A173147  Numbers n such that exactly one of prime(n-1) and prime(n+1) is a
 *          generalized cuban prime (A007645).
 * https://oeis.org/A173147
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = k-th n >= 2 such that exactly one of prime(n-1),
 *            prime(n+1) is 3 or == 1 (mod 3); found by search
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A173147_next(uint64_t p) {
    p++;
    while (!is_prime_u64(p)) p++;
    return p;
}

static int A173147_cuban(uint64_t p) {
    return p == 3 || p % 3 == 1;
}

seq_t a(idx_t n) {
    /* window at index m=2: lo=prime(1)=2, mid=prime(2)=3, hi=prime(3)=5 */
    uint64_t lo = 2, mid = 3, hi = 5;
    idx_t m = 2;
    idx_t count = 0;
    while (1) {
        if (A173147_cuban(lo) != A173147_cuban(hi)) {
            count++;
            if (count == n) return (seq_t)m;
        }
        lo = mid;
        mid = hi;
        hi = A173147_next(hi);
        m++;
    }
}
