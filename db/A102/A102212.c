/*
 * A102212  Numbers m with A102210(m) = 1.
 * https://oeis.org/A102212
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m such that exactly one prime p has (p & m) = p
 *            (A102210(m) = 1); found by search with submask enumeration
 * Range:     u8 n <= 78, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A102212_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static bool A102212_good(uint64_t m)
{
    int cnt = 0;
    uint64_t s = m;
    while (s > 0) {
        if (A102212_isp(s)) {
            if (++cnt > 1) return false;
        }
        s = (s - 1) & m;
    }
    return cnt == 1;
}

static uint64_t *A102212_arr = NULL;
static size_t A102212_cnt = 0, A102212_cap = 0;
static uint64_t A102212_last = 0;

seq_t a(idx_t n)
{
    while (A102212_cnt < (size_t)n) {
        A102212_last++;
        if (A102212_good(A102212_last)) {
            if (A102212_cnt >= A102212_cap) {
                size_t nc = A102212_cap ? A102212_cap * 2 : 256;
                uint64_t *t = (uint64_t *)realloc(A102212_arr, nc * sizeof(uint64_t));
                if (!t) return 0;
                A102212_arr = t;
                A102212_cap = nc;
            }
            A102212_arr[A102212_cnt++] = A102212_last;
        }
    }
    return (seq_t)A102212_arr[n - 1];
}
