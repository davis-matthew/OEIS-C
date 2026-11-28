/*
 * A249716  The least nonsquarefree number on row n of Pascal's triangle, or 1
 *          if all the terms on that row are squarefree.
 * https://oeis.org/A249716
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   least nonsquarefree C(n,k), 1 if none; C(n,k) grows up to k = n/2, so it is C(n,k) for
 *            the least k with p^2 | C(n,k) for some prime p <= n (Legendre valuations; exact value)
 * Range:     u8 n <= 12, u16 n <= 30, u32 n <= 46, u64 n <= 142,
 *            u128 n <= 670, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t vfact(uint64_t m, uint64_t p) { uint64_t v = 0; while (m) { m /= p; v += m; } return v; }

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    for (uint64_t k = 0; 2 * k <= N; k++) {
        int nsf = 0;
        for (uint64_t p = 2; p <= N && !nsf; p++) {
            int pr = 1;
            for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr && vfact(N, p) - vfact(k, p) - vfact(N - k, p) >= 2) nsf = 1;
        }
        if (nsf) {
            bn c = {0};
            bn_set_u64(&c, 1);
            for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(&c, N - k + i); bn_divmod_u32(&c, (uint32_t)i); }
            seq_t v = bn_to_seq(&c);
            bn_free(&c);
            return v;
        }
    }
    return 1;
}
