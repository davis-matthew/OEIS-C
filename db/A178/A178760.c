/*
 * A178760  Number of tests performed to find the n-th term of the EKG
 *          sequence A064413.
 * https://oeis.org/A178760
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of unused integers v, scanned upward from the
 *            smallest unused one, up to and including the first with gcd(v,
 *            A064413(n)) > 1 (computed by direct simulation of the EKG
 *            sequence A064413; a(1) = a(2) = 0)
 * Range:     u8 n <= 458, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static uint32_t *A178760_cnt = NULL;
static size_t A178760_have = 0;

static uint32_t A178760_gcd(uint32_t x, uint32_t y)
{
    while (y) { uint32_t t = x % y; x = y; y = t; }
    return x;
}

static void A178760_build(size_t m)
{
    size_t lim = 4 * m + 100;
    unsigned char *used = (unsigned char *)calloc(lim + 2, 1);
    uint32_t *c = (uint32_t *)calloc(m + 2, sizeof(uint32_t));
    if (!used || !c) exit(1);
    used[1] = 1; used[2] = 1;
    uint32_t prev = 2;
    uint32_t smin = 3;
    for (size_t k = 3; k <= m; k++) {
        while (used[smin]) smin++;
        uint32_t cnt = 0;
        uint32_t v = smin;
        for (;; v++) {
            if (used[v]) continue;
            cnt++;
            if (A178760_gcd(v, prev) > 1) break;
        }
        used[v] = 1;
        prev = v;
        c[k] = cnt;
    }
    free(used);
    free(A178760_cnt);
    A178760_cnt = c;
    A178760_have = m;
}

seq_t a(idx_t n)
{
    if (n <= 2) return (seq_t)0;
    if ((size_t)n > A178760_have) {
        size_t m = (size_t)n;
        if (m < 2 * A178760_have) m = 2 * A178760_have;
        if (m < 1000) m = 1000;
        A178760_build(m);
    }
    return (seq_t)A178760_cnt[(size_t)n];
}
