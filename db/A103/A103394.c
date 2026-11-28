/*
 * A103394  Semiprimes in A103374.
 * https://oeis.org/A103394
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th distinct semiprime value among A103374, where
 *            A103374(1..7) = 1 and A103374(n) = A103374(n-6) + A103374(n-7)
 *            for n > 7; computed by generating A103374 in order and testing
 *            each new value
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A103394_is_prime(seq_t m)
{
    if (m < 2) return false;
    if (m < 4) return true;
    if (m % 2 == 0) return false;
    for (seq_t p = 3; p <= m / p; p += 2)
        if (m % p == 0) return false;
    return true;
}

static bool A103394_is_semiprime(seq_t m)
{
    if (m < 4) return false;
    if (m % 2 == 0) return A103394_is_prime(m / 2);
    for (seq_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0)
            return A103394_is_prime(m / p);
    }
    return false;
}

seq_t a(idx_t n)
{
    seq_t s[7];
    idx_t count = 0;
    seq_t v, prev;
    int j;
    if (n < 1) return 0;
    for (j = 0; j < 7; j++) s[j] = 1;
    for (;;) {
        prev = s[6];
        v = s[0] + s[1];
        for (j = 0; j < 6; j++) s[j] = s[j + 1];
        s[6] = v;
        if (v < prev) return 0; /* overflow in a narrow seq_t */
        if (v == prev) continue;
        if (A103394_is_semiprime(v)) {
            count++;
            if (count == n) return v;
        }
    }
}
