/*
 * A103792  Index k of the first occurrence of A019565(2n-1) as the smallest
 *          term that makes prime(k)-A019565(2n-1) prime.
 * https://oeis.org/A103792
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  hard, nonn
 * Formula:   a(n) = least k such that prime(k)-s(n) is prime and
 *            prime(k)-s(i) is not prime for all i<n, where
 *            s(i)=A019565(2i-1); computed by a sieve search with a doubling
 *            limit
 * Range:     u8 n <= 8, u16 n <= 33, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static const uint32_t A103792_pr[64] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311
};

static uint64_t A103792_sq(uint64_t m)
{
    uint64_t r = 1;
    unsigned bit = 0;
    while (m != 0) {
        if (m & 1ULL) r *= (uint64_t)A103792_pr[bit];
        m >>= 1;
        ++bit;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t i, j, L, k, p;
    uint64_t *s = (uint64_t *)malloc((size_t)n * sizeof(uint64_t));
    unsigned char *comp;
    uint64_t sn;
    for (i = 1; i <= n; i++) s[i - 1] = A103792_sq(2 * i - 1);
    sn = s[n - 1];
    L = 65536;
    if (2 * sn + 1024 > L) L = 2 * sn + 1024;
    for (;;) {
        comp = (unsigned char *)calloc((size_t)(L + 1), 1);
        comp[0] = 1;
        comp[1] = 1;
        for (j = 2; j * j <= L; j++)
            if (!comp[j])
                for (k = j * j; k <= L; k += j) comp[k] = 1;
        k = 0;
        for (p = 2; p <= L; p++) {
            int ok;
            if (comp[p]) continue;
            k++;
            if (p < sn + 2 || comp[p - sn]) continue;
            ok = 1;
            for (i = 0; i + 1 < n; i++) {
                if (p > s[i] && !comp[p - s[i]]) { ok = 0; break; }
            }
            if (ok) {
                free(comp);
                free(s);
                return (seq_t)k;
            }
        }
        free(comp);
        L *= 2;
    }
}
