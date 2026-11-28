/*
 * A104624  Expansion of exp( arcsinh( -2*x ) ) in powers of x.
 * https://oeis.org/A104624
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(0) = 1, a(1) = -2, a(odd > 1) = 0, a(2k) = (-1)^(k-1) 2 Catalan(k-1)
 * Range:     i8 n <= 13, i16 n <= 21, i32 n <= 39, i64 n <= 73, i128 n <= 137,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* Catalan numbers by C(i) = Sum C(k) C(i-1-k) (exact mod 2^w in fixed widths) */
static seq_t *CT = NULL;
static uint64_t ncat = 0;

static seq_t cat(uint64_t m)
{
    if (m >= ncat) {
        uint64_t nn = ncat ? 2 * ncat : 64;
        while (nn <= m) nn *= 2;
        mem_free(CT);
        CT = mem_new(seq_t, nn);
        CT[0] = 1;
        for (uint64_t i = 1; i < nn; i++) { seq_t s = 0; for (uint64_t k = 0; k < i; k++) s += CT[k] * CT[i - 1 - k]; CT[i] = s; }
        ncat = nn;
    }
    return CT[m];
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (n == 1) return (seq_t)-2;
    if (n & 1) return 0;
    uint64_t k = (uint64_t)n / 2;
    seq_t v = (seq_t)2 * cat(k - 1);
    return ((k - 1) & 1) ? (seq_t)0 - v : v;
}
