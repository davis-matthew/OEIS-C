/*
 * A222639  Square root of the square part of the total number of arrangements
 *          of a set with n elements.
 * https://oeis.org/A222639
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A000522(n)/core(A000522(n))), where A000522(n) =
 *            n*A000522(n-1) + 1, A000522(0) = 1. Computed by trial primes p <
 *            100000: valuation of p in A000522(n) via the recurrence mod p^k
 *            (exact for those primes)
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t A222639_modrec(idx_t n, uint64_t q) {
    unsigned __int128 r = 1 % q;
    unsigned __int128 Q = q;
    for (idx_t i = 1; i <= n; i++) {
        r = ((unsigned __int128)i * r + 1) % Q;
    }
    return (uint64_t)r;
}

seq_t a(idx_t n) {
    const uint32_t LIM = 100000;
    static unsigned char *comp = 0;
    if (!comp) {
        comp = (unsigned char *)calloc(LIM + 1, 1);
        for (uint32_t i = 2; (uint64_t)i * i <= LIM; i++)
            if (!comp[i])
                for (uint32_t j = i * i; j <= LIM; j += i) comp[j] = 1;
    }
    seq_t result = 1;
    for (uint32_t p = 2; p <= LIM; p++) {
        if (comp[p]) continue;
        uint64_t q = (uint64_t)p * p;
        if (A222639_modrec(n, q) != 0) continue;
        int e = 2;
        const uint64_t CAP = (uint64_t)1 << 62;
        while (q <= CAP / p) {
            q *= p;
            if (A222639_modrec(n, q) == 0) e++;
            else break;
        }
        for (int k = 0; k < e / 2; k++) result = result * (seq_t)p;
    }
    return result;
}
