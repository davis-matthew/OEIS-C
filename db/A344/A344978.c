/*
 * A344978  Numbers k such that A011772(k) is equal to A344878(k), but k is
 *          not a power of prime.
 * https://oeis.org/A344978
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A011772(k) = A344878(k) and omega(k) > 1;
 *            found by search over k
 * Range:     u8 n <= 25, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A344978_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

/* returns true if k is a candidate: not a prime power, and A344878(k) = L < 2k */
static bool A344978_test(uint64_t k)
{
    uint64_t t = k, cap = 2 * k;
    unsigned __int128 L = 1;
    int om = 0;
    for (uint64_t p = 2; t > 1; ++p) {
        if (p * p > t) p = t;
        if (t % p) continue;
        int e = 0;
        uint64_t pe = 1;
        while (t % p == 0) { t /= p; e++; pe *= p; }
        if (p == 2) pe *= 2;
        uint64_t v = pe - 1;
        uint64_t g = A344978_gcd((uint64_t)(L % v ? L % v : v), v);
        if (v == 1) g = 1;
        else g = A344978_gcd(v, (uint64_t)(L % v));
        L = (L / g) * v;
        om++;
        if (L >= cap) return false;
    }
    if (om < 2) return false;
    uint64_t m = (uint64_t)L;
    if (m < 1) return false;
    /* k | m(m+1)/2 */
    unsigned __int128 tri = (unsigned __int128)m * (m + 1) / 2;
    if (tri % k) return false;
    /* minimality */
    for (uint64_t j = 1; j < m; ++j) {
        unsigned __int128 tj = (unsigned __int128)j * (j + 1) / 2;
        if (tj % k == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t last_n = 0, last_k = 0;
    uint64_t cnt, k;
    if (last_n != 0 && n >= last_n) { cnt = last_n; k = last_k; }
    else { cnt = 0; k = 1; }
    while (cnt < n) {
        ++k;
        if (A344978_test(k)) ++cnt;
    }
    last_n = cnt;
    last_k = k;
    return (seq_t)k;
}
