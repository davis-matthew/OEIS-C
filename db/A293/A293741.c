/*
 * A293741  Number of sets of nonempty words with a total of n letters over
 *          binary alphabet such that within each prefix of a word every
 *          letter of the alphabet is at least as frequent as the subsequent
 *          alphabet letter.
 * https://oeis.org/A293741
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: Product_{j>=1} (1+x^j)^A001405(j), A001405(j) =
 *            binomial(j, floor(j/2)); coefficient of x^n
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 29, u64 n <= 60, u128 n <= 121,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd_u64.h"

static seq_t A001405_a(idx_t n)
{
    idx_t k = n / 2;
    idx_t base = n - k;
    seq_t result = 1;
    idx_t i;
    for (i = 1; i <= k; i++) {
        uint64_t num = (uint64_t)(base + i);
        uint64_t den = (uint64_t)i;
        uint64_t g = gcd_u64(num, den);
        num /= g;
        den /= g;
        result = (result / (seq_t)den) * (seq_t)num;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t *p = mem_new(seq_t, (size_t)n + 1);
    seq_t *b = mem_new(seq_t, (size_t)n + 2);
    seq_t res;
    idx_t j, i, k;
    p[0] = 1;
    for (j = 1; j <= n; j++) {
        seq_t c = A001405_a(j);
        idx_t m = n / j;
        b[0] = 1;
        for (k = 1; k <= m; k++) {
            if ((seq_t)(k - 1) > c) { b[k] = 0; continue; }
            b[k] = b[k - 1] * (c - (seq_t)(k - 1)) / (seq_t)k;
        }
        for (i = n; i >= j; i--) {
            seq_t s = p[i];
            for (k = 1; k * j <= i && k <= m; k++) {
                s += b[k] * p[i - k * j];
            }
            p[i] = s;
        }
    }
    res = p[n];
    mem_free(p);
    mem_free(b);
    return res;
}
