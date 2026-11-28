/*
 * A083117  Smallest k such that k*n contains a single digit with
 *          multiplicity, or 0 if no such number exists.
 * https://oeis.org/A083117
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = least k with k n a repdigit: min over d of (d...d)/n for the shortest
 *            repdigit of digit d divisible by n; 0 if none (exact)
 * Range:     u8 n <= 12, u16 n <= 16, u32 n <= 16, u64 n <= 22, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn best = {0}, v = {0}, D = {0}, q = {0};
    int found = 0;
    bn_set_u64(&D, N);
    for (int d = 1; d <= 9; d++) {
        uint64_t r = (uint64_t)d % N, m = 1;
        while (r && m < N) { r = (r * 10 + (uint64_t)d) % N; m++; }
        if (r) continue;
        bn_set_u64(&v, 0);
        for (uint64_t i = 0; i < m; i++) { bn_mul_u32(&v, 10); bn_add_u64(&v, (uint64_t)d); }
        bn_divmod(&q, NULL, &v, &D);
        if (!found || bn_cmp(&q, &best) < 0) { bn_copy(&best, &q); found = 1; }
    }
    seq_t res = found ? bn_to_seq(&best) : (seq_t)0;
    bn_free(&best); bn_free(&v); bn_free(&D); bn_free(&q);
    return res;
}
