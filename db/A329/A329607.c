/*
 * A329607  a(n) = A007947(A122111(n)).
 * https://oeis.org/A329607
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007947(A122111(A071364(n))); equivalently, with e_1..e_k
 *            the exponents of n's prime factors in increasing prime order,
 *            a(n) = Product_{j=1..k} prime(e_j + e_{j+1} + ... + e_k)
 * Range:     u8 n <= 419, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/nth_prime.h"

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    uint64_t ex[64];
    int k = 0;
    if (m % 2 == 0) {
        uint64_t e = 0;
        while (m % 2 == 0) { m /= 2; e++; }
        ex[k++] = e;
    }
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            ex[k++] = e;
        }
    }
    if (m > 1) ex[k++] = 1;

    seq_t result = 1;
    uint64_t s = 0;
    for (int j = k - 1; j >= 0; --j) {
        s += ex[j];
        result *= (seq_t)nth_prime((idx_t)s);
    }
    return result;
}
