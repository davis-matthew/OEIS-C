/*
 * A151753  Leading digits of A151752.
 * https://oeis.org/A151753
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000030(A151752(n)), the leading digit of A151752(n).
 *            A151752: a(1)=5, a(i) = d(i)*10^(i-1) + a(i-1), where d(i) is
 *            the odd digit with d(i)*2^(i-1) == -k(i-1) (mod 5), k(1)=1, k(i)
 *            = (k(i-1) + d(i)*2^(i-1))/5. The leading digit of a(n) is d(n).
 *            k is held in a small multi-limb integer
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)5;

    static const int odd_digit[5] = {5, 1, 7, 3, 9};
    static const int inv5[5] = {0, 1, 3, 2, 4};

    size_t L = (size_t)(n / 32) + 4;
    uint32_t *k = (uint32_t *)calloc(L, sizeof(uint32_t));
    k[0] = 1;
    int pow2mod = 1; /* 2^(i-1) mod 5 */
    int d = 5;

    for (idx_t i = 2; i <= n; ++i) {
        pow2mod = (pow2mod * 2) % 5;
        /* k mod 5: 2^32 == 1 (mod 5), so sum the limbs */
        uint64_t s = 0;
        for (size_t j = 0; j < L; ++j) s += k[j] % 5;
        int kmod5 = (int)(s % 5);
        int negk = (5 - kmod5) % 5;
        int residue = (negk * inv5[pow2mod]) % 5;
        d = odd_digit[residue];
        if (i == n) break;

        /* k += d << (i-1) */
        size_t p = (size_t)(i - 1);
        size_t idx = p / 32;
        unsigned sh = (unsigned)(p % 32);
        uint64_t add = (uint64_t)d << sh;
        uint64_t carry = 0;
        for (size_t j = idx; j < L; ++j) {
            uint64_t cur = (uint64_t)k[j] + (add & 0xFFFFFFFFULL) + carry;
            k[j] = (uint32_t)cur;
            carry = cur >> 32;
            add >>= 32;
            if (add == 0 && carry == 0) break;
        }

        /* k /= 5 (exact) */
        uint64_t rem = 0;
        for (size_t j = L; j-- > 0;) {
            uint64_t cur = (rem << 32) | k[j];
            k[j] = (uint32_t)(cur / 5);
            rem = cur % 5;
        }
    }

    free(k);
    return (seq_t)d;
}
