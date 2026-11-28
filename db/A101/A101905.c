/*
 * A101905  a(1) = 1; a(n+1) = A101261(2n).
 * https://oeis.org/A101905
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(1) = 1; a(n+1) = A101261(2n), where A101261(2k) is the r-th
 *            smallest positive integer not yet used (1 counts as used), with
 *            r = 1 for odd k and r = A101261(k) for even k. Computed by
 *            direct sieve-like scan
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A101905_c = NULL;     /* A101905_c[k] = A101261(2k) */
static size_t A101905_cnt = 0, A101905_cap = 0;
static unsigned char *A101905_used = NULL;
static size_t A101905_ucap = 0, A101905_low = 2;

static void A101905_grow_used(size_t x)
{
    if (x < A101905_ucap) return;
    size_t nc = A101905_ucap ? A101905_ucap : 1024;
    while (nc <= x) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(A101905_used, nc);
    if (!t) abort();
    for (size_t j = A101905_ucap; j < nc; ++j) t[j] = 0;
    A101905_used = t;
    A101905_ucap = nc;
    A101905_used[1] = 1;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n == 1) return (seq_t)1;
    size_t need = (size_t)n - 1;
    if (A101905_cap <= need) {
        size_t nc = A101905_cap ? A101905_cap : 64;
        while (nc <= need) nc <<= 1;
        uint64_t *t = (uint64_t *)realloc(A101905_c, nc * sizeof(uint64_t));
        if (!t) abort();
        A101905_c = t;
        A101905_cap = nc;
    }
    A101905_grow_used(1);
    for (size_t k = A101905_cnt + 1; k <= need; ++k) {
        size_t r = (k & 1) ? 1 : (size_t)A101905_c[k >> 1];
        size_t x = A101905_low;
        size_t count = 0;
        for (;;) {
            A101905_grow_used(x);
            if (!A101905_used[x]) {
                ++count;
                if (count == r) break;
            }
            ++x;
        }
        A101905_used[x] = 1;
        A101905_c[k] = (uint64_t)x;
        while (A101905_low < A101905_ucap && A101905_used[A101905_low]) ++A101905_low;
        A101905_cnt = k;
    }
    return (seq_t)A101905_c[need];
}
