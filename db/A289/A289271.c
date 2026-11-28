/*
 * A289271  A bijective binary representation of the prime factorization of a
 *          number, shown in decimal (see Comments for precise definition).
 * https://oeis.org/A289271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{p^e || n} 2^c(p^e), where c(P) = Sum_{primes q < P}
 *            (number of m >= 1 with q^m < P, capped at e_q if q | n with
 *            exponent e_q). Computed by sieve and factoring
 * Range:     u8 n <= 12, u16 n <= 30, u32 n <= 82, u64 n <= 232,
 *            u128 n <= 592, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;

    idx_t pf[64];
    int ef[64];
    int k = 0;
    idx_t t = n;
    for (idx_t d = 2; d <= t / d; d++) {
        if (t % d == 0) {
            int e = 0;
            while (t % d == 0) {
                t /= d;
                e++;
            }
            pf[k] = d;
            ef[k] = e;
            k++;
        }
    }
    if (t > 1) {
        pf[k] = t;
        ef[k] = 1;
        k++;
    }

    size_t lim = (size_t)n;
    bool *comp = (bool *)malloc((lim + 1) * sizeof(bool));
    memset(comp, 0, (lim + 1) * sizeof(bool));
    for (size_t i = 2; i * i <= lim; i++) {
        if (!comp[i]) {
            for (size_t j = i * i; j <= lim; j += i)
                comp[j] = true;
        }
    }

    seq_t result = 0;
    for (int i = 0; i < k; i++) {
        idx_t P = 1;
        for (int j = 0; j < ef[i]; j++)
            P *= pf[i];
        unsigned long long cnt = 0;
        for (idx_t q = 2; q < P; q++) {
            if (comp[q])
                continue;
            unsigned long long tq = 0;
            for (idx_t pw = q; pw < P; pw *= q)
                tq++;
            for (int j = 0; j < k; j++) {
                if (pf[j] == q) {
                    if (tq > (unsigned long long)ef[j])
                        tq = (unsigned long long)ef[j];
                    break;
                }
            }
            cnt += tq;
        }
        result += ((seq_t)1 << cnt);
    }
    free(comp);
    return result;
}
