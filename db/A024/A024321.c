/*
 * A024321  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = (composite numbers).
 * https://oeis.org/A024321
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} s(j)*t(n-j+1), s(j)=1 if
 *            j=m(m+3)/2 (A023531), else 0; t = composites (sieve)
 * Range:     u8 n <= 44, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    uint64_t L = 2 * (uint64_t)n + 10;
    unsigned char *c = (unsigned char *)calloc(L + 1, 1);
    uint64_t *comp = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)n + 1));
    uint64_t i, cnt = 0;
    for (i = 2; i * i <= L; i++)
        if (!c[i])
            for (uint64_t j = i * i; j <= L; j += i) c[j] = 1;
    for (i = 4; i <= L && cnt < (uint64_t)n; i++)
        if (c[i]) comp[cnt++] = i;
    seq_t sum = 0;
    uint64_t k = ((uint64_t)n + 1) / 2;
    for (uint64_t m = 1;; m++) {
        uint64_t j = m * (m + 3) / 2;
        if (j > k) break;
        sum += (seq_t)comp[(uint64_t)n - j];
    }
    free(c);
    free(comp);
    return sum;
}
