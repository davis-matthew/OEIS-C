/*
 * A353381  Number of divisors of n not in A353355.
 * https://oeis.org/A353381
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} (1 - A353380(d)), i.e. the number of divisors d
 *            of n that are not in A353355. Computed by enumerating the
 *            divisors of n and testing each one for membership in A353355
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* Membership in A353355 is tested by counting the divisors of d in residue classes mod 3.
   Each prime p has weight +1 or -1, depending on the parity of pi(p), as in the validated A353355 code.
   d is in A353355 iff the count of divisors in class 1 equals the count in class 2. */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t ps[24];
    int es[24];
    int w[24];
    int k = 0, i;
    uint64_t p;
    if (m == 0) return (seq_t)0;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; e++; }
            ps[k] = p; es[k] = e; k++;
        }
    }
    if (m > 1) { ps[k] = m; es[k] = 1; k++; }
    if (k == 0) return (seq_t)0;

    /* parity of pi(p) for each prime factor, via a sieve up to the largest one */
    {
        uint64_t L = ps[0];
        unsigned char *comp;
        uint64_t j, cnt = 0, q;
        for (i = 1; i < k; i++) if (ps[i] > L) L = ps[i];
        comp = (unsigned char *)calloc((size_t)(L + 1), 1);
        for (q = 2; q <= L; q++) {
            if (!comp[q]) {
                cnt++;
                for (i = 0; i < k; i++)
                    if (ps[i] == q) w[i] = (cnt & 1) ? 1 : 2;
                if (q <= L / q)
                    for (j = q * q; j <= L; j += q) comp[j] = 1;
            }
        }
        free(comp);
    }

    {
        int t[24];
        long long count = 0;
        for (i = 0; i < k; i++) t[i] = 0;
        for (;;) {
            long long c[3] = {1, 0, 0};
            for (i = 0; i < k; i++) {
                if (t[i] > 0) {
                    long long nc[3] = {0, 0, 0};
                    int s, r;
                    for (s = 0; s <= t[i]; s++) {
                        int add = (s * w[i]) % 3;
                        for (r = 0; r < 3; r++)
                            nc[(r + add) % 3] += c[r];
                    }
                    c[0] = nc[0]; c[1] = nc[1]; c[2] = nc[2];
                }
            }
            if (c[1] != c[2]) count++;
            /* advance the odometer over exponent tuples */
            i = 0;
            while (i < k) {
                if (t[i] < es[i]) { t[i]++; break; }
                t[i] = 0;
                i++;
            }
            if (i == k) break;
        }
        return (seq_t)count;
    }
}
