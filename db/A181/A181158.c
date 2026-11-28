/*
 * A181158  Where records occur in A181157.
 * https://oeis.org/A181158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  more, nonn
 * Formula:   a(n) = n-th m with A181157(m) = m; computed by simulating
 *            A181157 (a(m) = (least k>=2 with #{earlier terms >= k} + 1 >
 *            floor(m/k)) - 1, capped at m)
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 15, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint32_t *A181158_suf = NULL;
static size_t A181158_cap = 0;
static uint64_t A181158_cur = 0;
static uint64_t *A181158_fp = NULL;
static size_t A181158_cnt = 0, A181158_fcap = 0;

static void A181158_ensure(size_t need)
{
    if (need <= A181158_cap) return;
    size_t nc = A181158_cap ? A181158_cap : 1024;
    while (nc < need) nc *= 2;
    uint32_t *p = (uint32_t *)realloc(A181158_suf, nc * sizeof(uint32_t));
    if (!p) abort();
    for (size_t i = A181158_cap; i < nc; ++i) p[i] = 0;
    A181158_suf = p;
    A181158_cap = nc;
}

static void A181158_step(void)
{
    uint64_t cur = ++A181158_cur;
    uint64_t lim = cur;
    if (lim > (uint64_t)A181158_cap - 1) lim = (uint64_t)A181158_cap - 1;
    uint64_t a = cur;
    for (uint64_t k = 2; k <= lim; ++k) {
        if ((uint64_t)A181158_suf[k] + 1 > cur / k) { a = k - 1; break; }
    }
    if (a >= 2) {
        A181158_ensure((size_t)a + 1);
        for (uint64_t k = 2; k <= a; ++k) A181158_suf[k] += 1;
    }
    if (a == cur) {
        if (A181158_cnt == A181158_fcap) {
            A181158_fcap = A181158_fcap ? A181158_fcap * 2 : 64;
            A181158_fp = (uint64_t *)realloc(A181158_fp, A181158_fcap * sizeof(uint64_t));
            if (!A181158_fp) abort();
        }
        A181158_fp[A181158_cnt++] = cur;
    }
}

seq_t a(idx_t n)
{
    if (A181158_cap == 0) A181158_ensure(1024);
    while (A181158_cnt < (size_t)n) A181158_step();
    return (seq_t)A181158_fp[(size_t)n - 1];
}
