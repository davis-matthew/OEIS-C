/*
 * A320012  Filter sequence combined from those proper divisors d of n for
 *          which 2 == d (mod 3); Restricted growth sequence transform of
 *          A319992.
 * https://oeis.org/A320012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A319992, where
 *            A319992(n) = Product_{d|n, d<n, d==2 mod 3} A019565(d); computed
 *            by labeling each n in order of first appearance of its (exactly
 *            compared) prime-exponent signature
 * Range:     u8 n <= 723, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A320012_NB 32

typedef struct {
    uint64_t h;
    uint32_t c[A320012_NB];
} A320012_cls;

static uint32_t *A320012_res = 0;
static idx_t A320012_done = 0;
static idx_t A320012_cap = 0;
static A320012_cls *A320012_cl = 0;
static size_t A320012_ncl = 0, A320012_clcap = 0;

static void A320012_add(uint32_t *c, idx_t d)
{
    int b = 0;
    while (d) {
        if (d & 1) c[b]++;
        d >>= 1;
        b++;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A320012_cap) {
        idx_t nc = n * 2 + 16;
        A320012_res = (uint32_t *)realloc(A320012_res, (size_t)(nc + 1) * sizeof(uint32_t));
        A320012_cap = nc;
    }
    while (A320012_done < n) {
        idx_t m = ++A320012_done;
        uint32_t c[A320012_NB];
        memset(c, 0, sizeof(c));
        for (idx_t d = 1; d <= m / d; ++d) {
            if (m % d == 0) {
                idx_t q = m / d;
                if (d < m && d % 3 == 2) A320012_add(c, d);
                if (q != d && q < m && q % 3 == 2) A320012_add(c, q);
            }
        }
        uint64_t h = 1469598103934665603ULL;
        for (int i = 0; i < A320012_NB; i++) {
            h ^= c[i];
            h *= 1099511628211ULL;
        }
        size_t k;
        for (k = 0; k < A320012_ncl; k++) {
            if (A320012_cl[k].h == h && memcmp(A320012_cl[k].c, c, sizeof(c)) == 0) break;
        }
        if (k == A320012_ncl) {
            if (A320012_ncl == A320012_clcap) {
                A320012_clcap = A320012_clcap ? A320012_clcap * 2 : 256;
                A320012_cl = (A320012_cls *)realloc(A320012_cl, A320012_clcap * sizeof(A320012_cls));
            }
            A320012_cl[k].h = h;
            memcpy(A320012_cl[k].c, c, sizeof(c));
            A320012_ncl++;
        }
        A320012_res[m] = (uint32_t)(k + 1);
    }
    return (seq_t)A320012_res[n];
}
