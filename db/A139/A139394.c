/*
 * A139394  a(n) = A024899(n)-A024898(n).
 * https://oeis.org/A139394
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = A024899(n) - A024898(n), where A024899 lists k with 6k+1
 *            prime and A024898 lists k with 6k-1 prime; computed with a sieve
 *            that doubles its limit until both sequences have n terms
 * Range:     u8 n <= 3000, u16 n <= 3000, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *g_plus = NULL;   /* k with 6k+1 prime */
static uint64_t *g_minus = NULL;  /* k with 6k-1 prime */
static size_t g_np = 0, g_nm = 0;
static uint64_t g_lim = 0;

static void A139394_build(uint64_t lim)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 2, 1);
    free(g_plus);
    free(g_minus);
    comp[0] = 1;
    comp[1] = 1;
    for (uint64_t i = 2; i * i <= lim + 1; i++) {
        if (!comp[i]) {
            for (uint64_t j = i * i; j <= lim + 1; j += i) comp[j] = 1;
        }
    }
    size_t maxk = (size_t)(lim / 6) + 2;
    g_plus = (uint64_t *)malloc(maxk * sizeof(uint64_t));
    g_minus = (uint64_t *)malloc(maxk * sizeof(uint64_t));
    g_np = 0;
    g_nm = 0;
    for (uint64_t k = 1; 6 * k + 1 <= lim; k++) {
        if (!comp[6 * k - 1]) g_minus[g_nm++] = k;
        if (!comp[6 * k + 1]) g_plus[g_np++] = k;
    }
    g_lim = lim;
    free(comp);
}

seq_t a(idx_t n)
{
    while (g_np < n || g_nm < n) {
        A139394_build(g_lim ? g_lim * 2 : 4096);
    }
    uint64_t p = g_plus[n - 1];
    uint64_t m = g_minus[n - 1];
    return (seq_t)(p - m);
}
