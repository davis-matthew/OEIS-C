/*
 * A190129  Inverse permutation to A190128.
 * https://oeis.org/A190129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, fini, full
 * Formula:   a(n) = position of n in the list of 1..10000 sorted
 *            lexicographically by base-3 representation (inverse of A190128);
 *            computed by sorting
 * Range:     u8 n <= 1, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static int A190129_cmp(const void *pa, const void *pb)
{
    uint32_t x = *(const uint32_t *)pa;
    uint32_t y = *(const uint32_t *)pb;
    char sx[24], sy[24];
    int lx = 0, ly = 0;
    uint32_t t = x;
    do { sx[lx++] = (char)(t % 3); t /= 3; } while (t);
    t = y;
    do { sy[ly++] = (char)(t % 3); t /= 3; } while (t);
    int i = lx - 1, j = ly - 1;
    while (i >= 0 && j >= 0) {
        if (sx[i] != sy[j]) return sx[i] < sy[j] ? -1 : 1;
        --i; --j;
    }
    if (lx < ly) return -1;
    if (lx > ly) return 1;
    return 0;
}

static uint32_t A190129_inv[10001];
static bool A190129_ready = false;

seq_t a(idx_t n)
{
    if (!A190129_ready) {
        static uint32_t arr[10000];
        for (uint32_t i = 0; i < 10000; ++i) arr[i] = i + 1;
        qsort(arr, 10000, sizeof(uint32_t), A190129_cmp);
        for (uint32_t i = 0; i < 10000; ++i) A190129_inv[arr[i]] = i + 1;
        A190129_ready = true;
    }
    if (n < 1 || n > 10000) return (seq_t)0;
    return (seq_t)A190129_inv[(unsigned)n];
}
