/*
 * A381541  Numbers appearing more than once in A048767 (Look-and-Say
 *          partition of prime indices).
 * https://oeis.org/A381541
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search over m >= 2; write m = Product prime(k_i)^e_i. Each
 *            preimage n of A048767 picks pairwise disjoint sets S_i of
 *            distinct prime indices with sum(S_i) = e_i. m is a term iff
 *            there are at least 2 such choices
 * Range:     u8 n <= 15, u16 n <= 17, u32 n <= 17, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"

static int A381541_sk;
static unsigned A381541_sv[20];
static int A381541_cnt;

static void A381541_sub(int i, unsigned rem, unsigned start, uint64_t used, uint64_t cur);

static void A381541_rec(int i, uint64_t used)
{
    if (A381541_cnt >= 2) return;
    if (i == A381541_sk) { A381541_cnt++; return; }
    A381541_sub(i, A381541_sv[i], 1, used, used);
}

/* split rem into distinct parts >= start, none already used */
static void A381541_sub(int i, unsigned rem, unsigned start, uint64_t used, uint64_t cur)
{
    if (A381541_cnt >= 2) return;
    if (rem == 0) { A381541_rec(i + 1, cur); return; }
    /* parts p with more parts to follow: need rem - p >= p + 1 */
    for (unsigned p = start; 2 * p + 1 <= rem && p < 64; p++) {
        if ((used >> p) & 1ULL) continue;
        A381541_sub(i, rem - p, p + 1, used, cur | (1ULL << p));
        if (A381541_cnt >= 2) return;
    }
    /* last part equal to rem */
    if (rem >= start && rem < 64 && !((used >> rem) & 1ULL))
        A381541_sub(i, 0, rem + 1, used, cur | (1ULL << rem));
}

static bool A381541_ok(uint64_t m)
{
    uint64_t pr[20], ex[20];
    size_t pc = 0;
    factor_u64(m, pr, ex, &pc);
    for (size_t i = 0; i < pc; i++) {
        if (ex[i] > 63) return false;
        A381541_sv[i] = (unsigned)ex[i];
    }
    A381541_sk = (int)pc;
    A381541_cnt = 0;
    A381541_rec(0, 0);
    return A381541_cnt >= 2;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_m = 2;

    while (cnt < (size_t)n) {
        uint64_t m = next_m++;
        if (A381541_ok(m)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                if (!terms) abort();
            }
            terms[cnt++] = m;
        }
    }
    return (seq_t)terms[(size_t)n - 1];
}
