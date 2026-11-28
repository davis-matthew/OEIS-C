/*
 * A377777  Least ludic multiple of n, or 0 if no such multiple exists.
 * https://oeis.org/A377777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n*A377778(n); search for the least multiple of n that is
 *            a ludic number (A003309) using a Fenwick-tree ludic sieve, 0 if
 *            none found (0 for n>3 divisible by 2 or 3)
 * Range:     u8 n <= 30, u16 n <= 1170, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static void A377777_fw_dec(uint32_t *t, size_t m, size_t p)
{
    while (p <= m) {
        t[p]--;
        p += p & (~p + 1);
    }
}

static size_t A377777_fw_find(const uint32_t *t, size_t m, size_t top, uint64_t k)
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

static unsigned char *A377777_flags = NULL;
static uint64_t A377777_built = 0;

static void A377777_build(uint64_t L)
{
    size_t m = (size_t)(L - 1);
    uint32_t *t = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    unsigned char *fl = (unsigned char *)calloc((size_t)L + 1, 1);
    size_t i, top;
    uint64_t rem = m;

    t[0] = 0;
    for (i = 1; i <= m; i++) t[i] = (uint32_t)(i & (~i + 1));
    top = 1;
    while (top * 2 <= m) top *= 2;

    fl[1] = 1;
    while (rem > 0) {
        size_t p = A377777_fw_find(t, m, top, 1);
        uint64_t k = (uint64_t)p + 1;
        uint64_t idx;
        fl[k] = 1;
        A377777_fw_dec(t, m, p);
        rem--;
        idx = k;
        while (idx <= rem) {
            size_t q = A377777_fw_find(t, m, top, idx);
            A377777_fw_dec(t, m, q);
            rem--;
            idx += k - 1;
        }
    }
    free(t);
    free(A377777_flags);
    A377777_flags = fl;
    A377777_built = L;
}

seq_t a(idx_t n)
{
    const uint64_t CAP = (uint64_t)1 << 24;
    uint64_t L, k, v;
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)2;
    if (n == 3) return (seq_t)3;
    if (n % 2 == 0 || n % 3 == 0) return (seq_t)0;
    if ((uint64_t)n > CAP) return (seq_t)0;

    L = (uint64_t)n * 64 + 1024;
    if (L < A377777_built) L = A377777_built;
    for (;;) {
        if (L > CAP) L = CAP;
        if (A377777_built < L) A377777_build(L);
        for (k = 1, v = (uint64_t)n; v <= A377777_built; k++, v += (uint64_t)n) {
            if (A377777_flags[v]) return (seq_t)n * (seq_t)k;
        }
        if (A377777_built >= CAP) return (seq_t)0;
        L = A377777_built * 2;
    }
}
