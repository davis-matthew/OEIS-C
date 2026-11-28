/*
 * A378249  Least perfect power > prime(n).
 * https://oeis.org/A378249
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min over e >= 2 of the least k^e > prime(n) (formed in 64/128-bit integers)
 * Range:     u8 n <= 53, u16 n <= 6495, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

static uint64_t *A378249_p = NULL;
static uint64_t A378249_np = 0, A378249_lim = 0;

static uint64_t A378249_pow(uint64_t k, int e)        /* k^e, saturated at 2^64-1 */
{
    unsigned __int128 r = 1;
    for (int i = 0; i < e; i++) { r *= k; if (r > UINT64_MAX) return UINT64_MAX; }
    return (uint64_t)r;
}

seq_t a(idx_t n)
{
    while (A378249_np < (uint64_t)n) {
        uint64_t L = A378249_lim ? 2 * A378249_lim : 1 << 16;
        unsigned char *s = (unsigned char *)calloc(L + 1, 1);
        free(A378249_p);
        A378249_p = (uint64_t *)malloc(sizeof(uint64_t) * (L / 2 + 2));
        A378249_np = 0;
        for (uint64_t i = 2; i <= L; i++) if (!s[i]) { A378249_p[A378249_np++] = i; for (uint64_t j = i * i; j <= L; j += i) s[j] = 1; }
        free(s);
        A378249_lim = L;
    }
    uint64_t p = A378249_p[n - 1], best = UINT64_MAX;
    for (int e = 2; e < 64; e++) {
        uint64_t k = (uint64_t)pow((double)p, 1.0 / e);
        if (k > 2) k -= 2; else k = 2;
        while (A378249_pow(k, e) <= p) k++;
        uint64_t v = A378249_pow(k, e);
        if (v < best) best = v;
    }
    return (seq_t)best;
}
