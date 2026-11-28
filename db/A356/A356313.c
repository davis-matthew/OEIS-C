/*
 * A356313  a(n) = 1 if {the least k >= n such that n and A276086(k) are
 *          coprime} is one of the primorial numbers (A002110), otherwise 0.
 * https://oeis.org/A356313
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if least k >= n with gcd(n, A276086(k)) = 1 is a
 *            primorial (A002110), else 0. Computed by search: gcd(n,
 *            A276086(k)) = 1 iff every nonzero primorial-base digit of k sits
 *            at a prime position p_i that does not divide n
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a356313_is_primorial(uint64_t k)
{
    static const uint32_t pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    uint64_t p = 1;
    int i;
    if (k == 1) return true;
    for (i = 0; i < 20; i++) {
        if (p > UINT64_MAX / pr[i]) return false;
        p *= pr[i];
        if (p == k) return true;
        if (p > k) return false;
    }
    return false;
}

seq_t a(idx_t n)
{
    static const uint32_t pr[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    uint64_t k = (uint64_t)n;
    for (;; k++) {
        uint64_t r = k;
        bool ok = true;
        int i;
        for (i = 0; i < 20 && r > 0; i++) {
            uint64_t d = r % pr[i];
            r /= pr[i];
            if (d != 0 && ((uint64_t)n % pr[i]) == 0) { ok = false; break; }
        }
        if (ok) break;
    }
    return (seq_t)(a356313_is_primorial(k) ? 1 : 0);
}
