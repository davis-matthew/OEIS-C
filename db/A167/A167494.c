/*
 * A167494  List of first differences of A167493 that are different from 1.
 * https://oeis.org/A167494
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   let b(1)=2, b(i)=b(i-1)+gcd(i,b(i-1)) for odd i,
 *            b(i)=b(i-1)+gcd(i-2,b(i-1)) for even i (A167493); a(n) = n-th
 *            value of b(i)-b(i-1) (i>=2) that is not 1; computed by direct
 *            iteration
 * Range:     u8 n <= 17, u16 n <= 104, u32 n <= 211, u64 n <= 211,
 *            u128 n <= 211, big any n
 * Validated: full, pass, 211 terms through n = 211 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef unsigned __int128 A167494_u128;

static A167494_u128 A167494_gcd(A167494_u128 x, A167494_u128 y)
{
    while (y) { A167494_u128 t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = 0;
    static size_t cnt = 0, cap = 0;
    static A167494_u128 prev = 2;
    static uint64_t i = 1;

    if (n == 0) return 0;
    while (cnt < (size_t)n) {
        i++;
        A167494_u128 g;
        if (i & 1ULL) g = A167494_gcd((A167494_u128)i, prev);
        else g = A167494_gcd((A167494_u128)(i - 2), prev);
        prev += g;
        if (g != 1) {
            if (cnt == cap) {
                size_t nc = cap ? cap * 2 : 256;
                uint64_t *p = (uint64_t *)malloc(nc * sizeof(uint64_t));
                for (size_t k = 0; k < cnt; k++) p[k] = cache[k];
                if (cache) free(cache);
                cache = p;
                cap = nc;
            }
            cache[cnt++] = (uint64_t)g;
        }
    }
    return (seq_t)cache[n - 1];
}
