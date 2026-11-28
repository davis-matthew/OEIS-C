/*
 * A276148  Even bisection of A276147.
 * https://oeis.org/A276148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A276147(2*n), where A276147(2k+1) = 2k+1 and A276147(2k)
 *            = A053669(2k) * A276147(A111701(2k))
 * Range:     u8 n <= 31, u16 n <= 1023, u32 n <= 15015, u64 n <= 15015,
 *            u128 n <= 15015, big any n
 * Validated: full, pass, 15015 terms through n = 15015 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A276148_isp(uint64_t q) {
    if (q < 2) return false;
    for (uint64_t d = 2; d * d <= q; d++)
        if (q % d == 0) return false;
    return true;
}

static uint64_t A276148_nextp(uint64_t p) {
    p++;
    while (!A276148_isp(p)) p++;
    return p;
}

static seq_t A276147_a(uint64_t n)
{
    seq_t result = 1;
    uint64_t cur = n;
    while (cur % 2 == 0) {
        uint64_t p = 2;
        while (cur % p == 0) p = A276148_nextp(p);
        result *= (seq_t)p;
        uint64_t m = cur;
        uint64_t q = 2;
        while (m % q == 0) {
            m /= q;
            if (m == 1) break;
            q = A276148_nextp(q);
        }
        cur = m;
    }
    result *= (seq_t)cur;
    return result;
}

seq_t a(idx_t n)
{
    return A276147_a((uint64_t)n * 2);
}
