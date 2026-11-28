/*
 * A085400  a(n) = abs(A085061(n-1) - A085061(n)).
 * https://oeis.org/A085400
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = abs(A085061(n-1) - A085061(n)); computed by simulating
 *            A085061 (a(0)=1; step n uses the smallest unused prime p such
 *            that 2*b+p or 2*b-p is composite, taking b+p if possible), a(n)
 *            = that p
 * Range:     u8 n <= 11, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint32_t *A085400_pl = NULL;
static size_t A085400_pc = 0;
static unsigned char *A085400_used = NULL;
static seq_t *A085400_d = NULL;
static size_t A085400_len = 0, A085400_cap = 0;
static seq_t A085400_cur = 1;
static size_t A085400_first = 0;

static void A085400_init(void)
{
    const size_t lim = 2000000;
    unsigned char *s = (unsigned char *)calloc(lim + 1, 1);
    size_t i, j, cnt = 0;
    for (i = 2; i * i <= lim; ++i)
        if (!s[i])
            for (j = i * i; j <= lim; j += i) s[j] = 1;
    for (i = 2; i <= lim; ++i) if (!s[i]) ++cnt;
    A085400_pl = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    cnt = 0;
    for (i = 2; i <= lim; ++i) if (!s[i]) A085400_pl[cnt++] = (uint32_t)i;
    A085400_pc = cnt;
    free(s);
    A085400_used = (unsigned char *)calloc(A085400_pc, 1);
    A085400_cap = 64;
    A085400_d = mem_new(seq_t, A085400_cap);
}

static bool A085400_composite(seq_t m)
{
    size_t i;
    if (m <= 1) return false;
    for (i = 0; i < A085400_pc; ++i) {
        seq_t p = (seq_t)A085400_pl[i];
        if (p * p > m) break;
        if (m % p == 0) return true;
    }
    return false;
}

seq_t a(idx_t n)
{
    if (A085400_pl == NULL) A085400_init();
    while (A085400_len < (size_t)n) {
        seq_t b = A085400_cur;
        size_t pi;
        seq_t chosen = b;
        seq_t dd = 0;
        while (A085400_used[A085400_first]) ++A085400_first;
        for (pi = A085400_first; pi < A085400_pc; ++pi) {
            seq_t d;
            if (A085400_used[pi]) continue;
            d = (seq_t)A085400_pl[pi];
            if (A085400_composite(b + b + d)) {
                chosen = b + d;
            } else if (b > d && A085400_composite(b + b - d)) {
                chosen = b - d;
            } else {
                continue;
            }
            A085400_used[pi] = 1;
            dd = d;
            break;
        }
        A085400_cur = chosen;
        if (A085400_len == A085400_cap) {
            A085400_cap <<= 1;
            A085400_d = mem_resize(seq_t, A085400_d, A085400_cap);
        }
        A085400_d[A085400_len++] = dd;
    }
    return A085400_d[(size_t)n - 1];
}
