/*
 * A189209  Zero-one sequence based on the sequence of odd primes:
 *          a(A065091(k))=a(k); a(v(k))=1-a(k), where v=A065090 and a(1)=0,
 *          a(2)=1.
 * https://oeis.org/A189209
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2)=0; for n>=3: if n is the k-th odd prime (k=pi(n)-1)
 *            then a(n)=a(k), else n=A065090(k) with k=n-pi(n)+1 and
 *            a(n)=1-a(k). Computed with a prime-counting sieve
 * Range:     u8 n <= 135, u16 n <= 135, u32 n <= 135, u64 n <= 135,
 *            u128 n <= 135, big any n
 * Validated: partial, pass, 135 terms through n = 135 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    static uint32_t *pi = NULL;
    static uint64_t cap = 0;

    if (n > cap || pi == NULL) {
        uint64_t lim = (uint64_t)n;
        if (lim < 1024) lim = 1024;
        if (lim < cap * 2) lim = cap * 2;
        uint32_t *np = (uint32_t *)malloc((lim + 1) * sizeof(uint32_t));
        unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
        if (!np || !comp) { free(np); free(comp); return (seq_t)0; }
        for (uint64_t i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
        np[0] = 0; np[1] = 0;
        for (uint64_t i = 2; i <= lim; i++)
            np[i] = np[i - 1] + (comp[i] ? 0 : 1);
        free(comp);
        free(pi);
        pi = np;
        cap = lim;
    }

    uint64_t m = (uint64_t)n;
    unsigned flip = 0;
    while (m >= 3) {
        if (pi[m] > pi[m - 1]) {
            m = (uint64_t)pi[m] - 1;
        } else {
            flip ^= 1;
            m = m - (uint64_t)pi[m] + 1;
        }
    }
    unsigned base = (m == 1) ? 1u : 0u;
    return (seq_t)(base ^ flip);
}
