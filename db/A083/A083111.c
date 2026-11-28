/*
 * A083111  Diagonal of A083110.
 * https://oeis.org/A083111
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = last term of row n of A083110, found by search: take the
 *            first n-1 integers coprime to n (product P), then a(n) is the
 *            least x > (n-1)-th coprime with x*P == -1 (mod n); a(1) = 1
 * Range:     u8 n <= 59, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A083111_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t A083111_inv(uint64_t a, uint64_t m)
{
    int64_t r0 = (int64_t)m, r1 = (int64_t)(a % m);
    int64_t t0 = 0, t1 = 1;
    while (r1 != 0) {
        int64_t q = r0 / r1;
        int64_t t = r0 - q * r1; r0 = r1; r1 = t;
        t = t0 - q * t1; t0 = t1; t1 = t;
    }
    if (t0 < 0) t0 += (int64_t)m;
    return (uint64_t)t0;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k <= 1) return (seq_t)1;
    uint64_t count = 0, cand = 1, last = 0;
    uint64_t prod = 1 % k;
    while (count < k - 1) {
        if (A083111_gcd(cand, k) == 1) {
            prod = (uint64_t)(((unsigned __int128)prod * (cand % k)) % k);
            last = cand;
            ++count;
        }
        ++cand;
    }
    uint64_t inv = A083111_inv(prod, k);
    uint64_t r = (uint64_t)(((unsigned __int128)(k - 1) * inv) % k);
    uint64_t x = r;
    if (last + 1 > r) {
        uint64_t d = last + 1 - r;
        x = r + ((d + k - 1) / k) * k;
    }
    return (seq_t)x;
}
