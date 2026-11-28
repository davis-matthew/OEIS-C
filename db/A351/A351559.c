/*
 * A351559  a(n) = A048675(gcd(sigma(n), A019565(n))).
 * https://oeis.org/A351559
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A048675(gcd(sigma(n), A019565(n))) = n AND A351560(n),
 *            i.e. bit k of a(n) is set iff bit k of n is set and prime(k+1)
 *            divides sigma(n)
 * Range:     u8 n <= 273, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static const uint32_t A351559_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

seq_t a(idx_t n)
{
    uint64_t fp[64];
    uint64_t fe[64];
    size_t cnt = 0;
    uint64_t m = (uint64_t)n;
    uint64_t p;

    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            fp[cnt] = p;
            fe[cnt] = e;
            ++cnt;
        }
    }
    if (m > 1) {
        fp[cnt] = m;
        fe[cnt] = 1;
        ++cnt;
    }

    seq_t result = 0;
    unsigned k;
    for (k = 0; k < 64; ++k) {
        if (!((((uint64_t)n) >> k) & 1ULL)) continue;
        uint64_t q = A351559_primes[k];
        uint64_t prod = 1 % q;
        size_t i;
        for (i = 0; i < cnt && prod != 0; ++i) {
            uint64_t pm = fp[i] % q;
            uint64_t term = 1 % q;
            uint64_t pw = 1 % q;
            uint64_t j;
            for (j = 0; j < fe[i]; ++j) {
                pw = (pw * pm) % q;
                term = (term + pw) % q;
            }
            prod = (prod * term) % q;
        }
        if (prod == 0) {
            result |= ((seq_t)1 << k);
        }
    }
    return result;
}
