/*
 * A138239  Triangle read by rows: T(n,k) = A000040(k) if A002445(n) mod
 *          A000040(k) = 0, otherwise 1.
 * https://oeis.org/A138239
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = prime(k) if (prime(k)-1) divides 2n (n>=1), else 1;
 *            T(0,1)=1; a(m) is the flattened triangle, row n has n+1 entries
 *            (k=1..n+1)
 * Range:     u8 n <= 5150, u16 n <= 5150, u32 n <= 5150, u64 n <= 5150,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool t138239_is_prime(uint64_t p) {
    if (p < 2) return false;
    for (uint64_t i = 2; i * i <= p; i++)
        if (p % i == 0) return false;
    return true;
}

static uint64_t t138239_kth_prime(uint64_t k) {
    uint64_t c = 1, cnt = 0;
    while (cnt < k) {
        c++;
        if (t138239_is_prime(c)) cnt++;
    }
    return c;
}

seq_t a(idx_t n) {
    uint64_t r = 0;
    uint64_t m = (uint64_t)n;
    while (m >= r + 1) {
        m -= r + 1;
        r++;
    }
    /* row r, column k = m + 1 */
    if (r == 0) return (seq_t)1;
    uint64_t p = t138239_kth_prime(m + 1);
    if ((2 * r) % (p - 1) == 0) return (seq_t)p;
    return (seq_t)1;
}
