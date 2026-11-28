/*
 * A100211  Inverse to A100208.
 * https://oeis.org/A100211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A100208 (inverse permutation); computed
 *            by simulating A100208: b(1)=1, b(k)=least unused m with
 *            m^2+b(k-1)^2 prime
 * Range:     u8 n <= 5, u16 n <= 151, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static idx_t *A100211_pos = NULL;   /* position of each value (0 = unused) */
static idx_t A100211_cap = 0;
static idx_t A100211_len = 0;
static idx_t A100211_lo = 2;
static seq_t A100211_prev;

static void A100211_ensure(idx_t need)
{
    if (need <= A100211_cap)
        return;
    idx_t nc = A100211_cap ? A100211_cap * 2 : 64;
    while (nc < need)
        nc *= 2;
    idx_t *t = (idx_t *)realloc(A100211_pos, (size_t)nc * sizeof(idx_t));
    if (!t)
        exit(EXIT_FAILURE);
    memset(t + A100211_cap, 0, (size_t)(nc - A100211_cap) * sizeof(idx_t));
    A100211_pos = t;
    A100211_cap = nc;
}

static void A100211_step(void)
{
    while (A100211_lo < A100211_cap && A100211_pos[A100211_lo])
        ++A100211_lo;
    idx_t m = A100211_lo;
    for (;; ++m) {
        if (m < A100211_cap && A100211_pos[m])
            continue;
        seq_t mm = (seq_t)m;
        seq_t s = mm * mm + A100211_prev * A100211_prev;
        if (is_prime_seq(s))
            break;
    }
    A100211_ensure(m + 1);
    A100211_pos[m] = ++A100211_len;
    A100211_prev = (seq_t)m;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (A100211_len == 0) {
        A100211_ensure(64);
        A100211_pos[1] = 1;
        A100211_len = 1;
        A100211_prev = (seq_t)1;
        A100211_lo = 2;
    }
    while (n >= A100211_cap || A100211_pos[n] == 0)
        A100211_step();
    return (seq_t)A100211_pos[n];
}
