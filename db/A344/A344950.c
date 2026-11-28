/*
 * A344950  Numbers k such that #0's = #1's in the k-th word in A341258.
 * https://oeis.org/A344950
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that word w(k) of A341258 has equal numbers
 *            of 0's and 1's; computed by search
 * Range:     u8 n <= 28, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344950_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344950_bit(uint64_t k)
{
    return (A344950_L(k + 1) - A344950_L(k) == 2) ? 0 : 1;
}

static uint64_t A344950_parent(uint64_t k)
{
    uint64_t L = A344950_L(k);
    if (A344950_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

static int *A344950_bal = 0;       /* balance (#1 - #0) of w(k) */
static uint64_t A344950_cap = 0;
static uint64_t *A344950_terms = 0;
static uint64_t A344950_tcap = 0;
static uint64_t A344950_cnt = 0;
static uint64_t A344950_k = 0;

seq_t a(idx_t n)
{
    while (A344950_cnt < (uint64_t)n) {
        uint64_t k = ++A344950_k;
        if (k >= A344950_cap) {
            uint64_t nc = A344950_cap ? A344950_cap * 2 : 1024;
            A344950_bal = (int *)realloc(A344950_bal, nc * sizeof(int));
            A344950_cap = nc;
        }
        int b;
        if (k == 1) b = -1;
        else if (k == 2) b = 1;
        else {
            int bt = A344950_bit(k);
            b = (bt ? 1 : -1) + A344950_bal[A344950_parent(k)];
        }
        A344950_bal[k] = b;
        if (b == 0) {
            if (A344950_cnt >= A344950_tcap) {
                uint64_t nc = A344950_tcap ? A344950_tcap * 2 : 256;
                A344950_terms = (uint64_t *)realloc(A344950_terms, nc * sizeof(uint64_t));
                A344950_tcap = nc;
            }
            A344950_terms[A344950_cnt++] = k;
        }
    }
    return (seq_t)A344950_terms[n - 1];
}
