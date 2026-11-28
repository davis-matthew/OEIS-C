/*
 * A132589  a(n) = gcd(A038566(n), n).
 * https://oeis.org/A132589
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(A038566(n), n); A038566(n) found by a totient-sum
 *            scan for the denominator, then the k-th residue coprime to it
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 104 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t A132589_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    static uint64_t *cum = NULL;   /* cum[i] = sum_{k<=i} phi(k) */
    static uint64_t limit = 0;

    while (cum == NULL || cum[limit] < (uint64_t)n) {
        uint64_t nl = (limit == 0) ? 16 : limit * 2;
        uint64_t *phi = (uint64_t *)malloc((nl + 1) * sizeof(uint64_t));
        uint64_t *nc  = (uint64_t *)malloc((nl + 1) * sizeof(uint64_t));
        if (!phi || !nc) exit(1);
        for (uint64_t i = 0; i <= nl; ++i) phi[i] = i;
        for (uint64_t p = 2; p <= nl; ++p) {
            if (phi[p] == p) {
                for (uint64_t j = p; j <= nl; j += p)
                    phi[j] -= phi[j] / p;
            }
        }
        nc[0] = 0;
        for (uint64_t i = 1; i <= nl; ++i) nc[i] = nc[i - 1] + phi[i];
        free(phi);
        free(cum);
        cum = nc;
        limit = nl;
    }

    uint64_t nn = (uint64_t)n;
    uint64_t low = 1, high = limit;
    while (low < high) {
        uint64_t mid = low + (high - low) / 2;
        if (cum[mid] >= nn) high = mid;
        else low = mid + 1;
    }
    uint64_t d = low;
    uint64_t k = nn - cum[d - 1];
    uint64_t counter = 0, num = 0;
    for (uint64_t i = 1; i <= d; ++i) {
        if (A132589_gcd(i, d) == 1) {
            if (++counter == k) { num = i; break; }
        }
    }
    return (seq_t)A132589_gcd(num, nn);
}
