/*
 * A192490  Characteristic function of ludic numbers (A003309).
 * https://oeis.org/A192490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if n is a ludic number (A003309), else 0; computed by
 *            the ludic sieve (Fenwick tree)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void A003309_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t A003309_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
{
    size_t pos = 0;
    size_t step;
    for (step = top; step > 0; step >>= 1) {
        size_t nx = pos + step;
        if (nx <= m && t[nx] < k) {
            pos = nx;
            k -= t[nx];
        }
    }
    return pos + 1;
}

static unsigned char *A192490_marks = NULL;
static uint64_t A192490_built = 0;

static void A192490_build(uint64_t L)
{
    size_t m = (size_t)(L - 1);
    uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    unsigned char *mk = (unsigned char *)calloc((size_t)L + 2, 1);
    size_t i, top;
    uint64_t rem = m;

    t[0] = 0;
    for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
    top = 1;
    while (top * 2 <= m) top *= 2;

    mk[1] = 1;
    while (rem > 0) {
        size_t p = A003309_fw_find(t, m, top, 1);
        uint64_t k = (uint64_t)p + 1;
        uint64_t idx;
        mk[k] = 1;
        A003309_fw_dec(t, m, p);
        rem--;
        idx = k;
        while (idx <= rem) {
            size_t q = A003309_fw_find(t, m, top, idx);
            A003309_fw_dec(t, m, q);
            rem--;
            idx += k - 1;
        }
    }
    free(t);
    free(A192490_marks);
    A192490_marks = mk;
    A192490_built = L;
}

seq_t a(idx_t n)
{
    if (n > A192490_built || A192490_marks == NULL) {
        uint64_t L = (uint64_t)n;
        if (L < 100) L = 100;
        if (L < A192490_built * 2) L = A192490_built * 2;
        A192490_build(L);
    }
    return (seq_t)(A192490_marks[n] ? 1 : 0);
}
