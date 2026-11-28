/*
 * A362332  For n > 1, if n appears in the sequence then a(n) = lastindex(n),
 *          where lastindex(n) is the index of the last appearance of n.
 *          Otherwise a(n+1) = a(n)/(n+1) if (n+1)|a(n), otherwise a(n)*(n+1),
 *          a(1) = 1 and a(2) = 1*2.
 * https://oeis.org/A362332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(2) = 2; for n > 2: a(n) = last index of n if n occurred earlier, else a(n-1)/n if
 *            n | a(n-1), else a(n-1) n (exact values)
 * Range:     u8 n <= 8, u16 n <= 10, u32 n <= 32, u64 n <= 46, u128 n <= 147,
 *            big any n
 * Validated: full, pass, 4306 terms through n = 4306 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* values kept exactly; occurrences are recorded only for values below 2^64
   (only those can equal a later index n) */
static bn *A = NULL;
static uint64_t cnt = 1, cap = 0;
static uint64_t *sv = NULL, *si = NULL, ns = 0, scap = 0;

static void note(const bn *v, uint64_t i)
{
    if (!bn_fits_u64(v)) return;
    uint64_t x = bn_low_u64(v);
    for (uint64_t j = 0; j < ns; j++) if (sv[j] == x) { si[j] = i; return; }
    if (ns == scap) { scap = scap ? 2 * scap : 256; sv = (uint64_t *)realloc(sv, scap * 8); si = (uint64_t *)realloc(si, scap * 8); }
    sv[ns] = x; si[ns] = i; ns++;
}

static uint64_t last(uint64_t x)
{
    for (uint64_t j = 0; j < ns; j++) if (sv[j] == x) return si[j];
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    while (cnt <= N) {
        if (cnt == cap || !A) { uint64_t nc = cap ? 2 * cap : 1024; A = (bn *)realloc(A, nc * sizeof(bn)); for (uint64_t i = cap; i < nc; i++) { bn z = {0}; A[i] = z; } cap = nc; }
        uint64_t i = cnt;
        if (i <= 2) bn_set_u64(&A[i], i);
        else {
            uint64_t L = last(i);
            if (L) bn_set_u64(&A[i], L);
            else if (bn_mod_u32(&A[i - 1], (uint32_t)i) == 0) { bn_copy(&A[i], &A[i - 1]); bn_divmod_u32(&A[i], (uint32_t)i); }
            else { bn_copy(&A[i], &A[i - 1]); bn_mul_u64(&A[i], i); }
        }
        note(&A[i], i);
        cnt++;
    }
    return bn_to_seq(&A[N]);
}
