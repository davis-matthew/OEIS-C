/*
 * A170822  Let p = n-th prime; a(n) = (p-1)/(order of A170821(n) mod p).
 * https://oeis.org/A170822
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   p = prime(n); k = smallest k>=0 with 4k == 3 (mod p) (A170821);
 *            a(n) = (p-1)/ord_p(k), where ord_p(k) is the multiplicative
 *            order of k mod p
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A170822_nth_prime(uint64_t n)
{
    uint64_t count = 0, c = 1;
    while (count < n) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) count++;
    }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t p = A170822_nth_prime((uint64_t)n);
    if (p < 5) return 0;
    uint64_t inv4 = ((p & 3ULL) == 3ULL) ? (p + 1) / 4 : (3 * p + 1) / 4;
    uint64_t k = (3 * inv4) % p;
    if (k <= 1) return (seq_t)(p - 1);
    uint64_t x = k, ord = 1;
    while (x != 1) {
        x = (uint64_t)(((unsigned __int128)x * k) % p);
        ord++;
    }
    return (seq_t)((p - 1) / ord);
}
