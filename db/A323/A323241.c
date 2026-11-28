/*
 * A323241  Lexicographically earliest sequence such that a(i) = a(j) => f(i)
 *          = f(j) for all i, j, where f(n<=2) = -n, f(n) = 0 if n is an odd
 *          number > 1, and f(n) = A300226(n) for even numbers >= 4.
 * https://oeis.org/A323241
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth (first-occurrence) filter of f(n),
 *            where f(1)=-1, f(2)=-2, f(n)=0 for odd n>1, f(n)=A300226(n) for
 *            even n>=4; computed by incremental search over keys (kind,
 *            omega(n), n/lpf(n))
 * Range:     u8 n <= 3999, u16 n <= 100000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static void A323241_key(uint64_t i, uint64_t *k1, uint64_t *k2)
{
    if (i == 1) { *k1 = 0; *k2 = 0; return; }
    if (i == 2) { *k1 = 1; *k2 = 0; return; }
    if (i & 1ULL) { *k1 = 2; *k2 = 0; return; }
    uint64_t m = i, largest = 0, om = 0;
    while ((m & 1ULL) == 0) { largest = 2; m >>= 1; }
    om = 1;
    for (uint64_t f = 3; f <= m / f; f += 2) {
        if (m % f == 0) {
            largest = f;
            om++;
            while (m % f == 0) m /= f;
        }
    }
    if (m > 1) { largest = m; om++; }
    *k1 = 3 + om;
    *k2 = i / largest;
}

seq_t a(idx_t n)
{
    static uint64_t *K1 = NULL, *K2 = NULL;   /* distinct keys */
    static uint32_t *ids = NULL;              /* a(i) values */
    static uint64_t nk = 0, kcap = 0, icap = 0, done = 0;

    if (n == 0) return 0;
    if (n > icap) {
        uint64_t nc = icap ? icap * 2 : 64;
        while (nc < n) nc *= 2;
        uint32_t *p = (uint32_t *)realloc(ids, nc * sizeof(uint32_t));
        if (!p) exit(EXIT_FAILURE);
        ids = p;
        icap = nc;
    }
    for (uint64_t i = done + 1; i <= n; ++i) {
        uint64_t k1, k2;
        A323241_key(i, &k1, &k2);
        uint64_t id = 0;
        for (uint64_t k = 0; k < nk; ++k) {
            if (K1[k] == k1 && K2[k] == k2) { id = k + 1; break; }
        }
        if (id == 0) {
            if (nk == kcap) {
                uint64_t nc = kcap ? kcap * 2 : 64;
                uint64_t *p1 = (uint64_t *)realloc(K1, nc * sizeof(uint64_t));
                if (!p1) exit(EXIT_FAILURE);
                K1 = p1;
                uint64_t *p2 = (uint64_t *)realloc(K2, nc * sizeof(uint64_t));
                if (!p2) exit(EXIT_FAILURE);
                K2 = p2;
                kcap = nc;
            }
            K1[nk] = k1;
            K2[nk] = k2;
            ++nk;
            id = nk;
        }
        ids[i - 1] = (uint32_t)id;
    }
    if (n > done) done = n;
    return (seq_t)ids[n - 1];
}
