/*
 * A032568  Quotient of 'base-18' division described in A032567.
 * https://oeis.org/A032568
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search, not a closed form. For each digit length d and each
 *            candidate quotient q, find all k with d decimal digits d_i such
 *            that Sum_i d_i*(18^i - q*10^i) = 0, using branch-and-bound over
 *            the digits from the most significant one down. The solutions are
 *            sorted by k, and a(n) is the quotient q of t...
 * Range:     u8 n <= 78, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

#define A032568_MAXD 28

typedef struct {
    unsigned __int128 k;
    uint64_t q;
} A032568_sol;

static __int128 A032568_C[A032568_MAXD + 1];
static __int128 A032568_LO[A032568_MAXD + 2];
static __int128 A032568_HI[A032568_MAXD + 2];
static int A032568_D = 0;
static uint64_t A032568_curq = 0;

static A032568_sol *A032568_buf = NULL;
static size_t A032568_bn = 0, A032568_bcap = 0;

static void A032568_push(unsigned __int128 k, uint64_t q)
{
    if (A032568_bn == A032568_bcap) {
        size_t nc = A032568_bcap ? A032568_bcap * 2 : 64;
        A032568_sol *t = (A032568_sol *)realloc(A032568_buf, nc * sizeof(A032568_sol));
        if (!t)
            return;
        A032568_buf = t;
        A032568_bcap = nc;
    }
    A032568_buf[A032568_bn].k = k;
    A032568_buf[A032568_bn].q = q;
    A032568_bn++;
}

static void A032568_dfs(int i, __int128 S, unsigned __int128 k)
{
    if (i < 0) {
        if (S == 0)
            A032568_push(k, A032568_curq);
        return;
    }
    int x0 = (i == A032568_D - 1) ? 1 : 0;
    for (int x = x0; x <= 9; ++x) {
        __int128 S2 = S + (__int128)x * A032568_C[i];
        /* remaining digits j < i contribute within [LO[i], HI[i]] */
        if (S2 < -A032568_HI[i] || S2 > -A032568_LO[i])
            continue;
        A032568_dfs(i - 1, S2, k * 10 + (unsigned __int128)x);
    }
}

static int A032568_cmp(const void *pa, const void *pb)
{
    const A032568_sol *a1 = (const A032568_sol *)pa;
    const A032568_sol *b1 = (const A032568_sol *)pb;
    if (a1->k < b1->k) return -1;
    if (a1->k > b1->k) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    static uint64_t *qs = NULL;
    static size_t nq = 0, qcap = 0;
    static int curD = 0;

    while ((idx_t)nq < n) {
        if (curD >= A032568_MAXD)
            return (seq_t)0;
        curD++;
        int d = curD;
        A032568_D = d;

        __int128 p18[A032568_MAXD + 1], p10[A032568_MAXD + 1];
        p18[0] = 1;
        p10[0] = 1;
        for (int i = 1; i <= d; ++i) {
            p18[i] = p18[i - 1] * 18;
            p10[i] = p10[i - 1] * 10;
        }
        __int128 qlo = p18[d - 1] / p10[d];
        if (qlo < 1)
            qlo = 1;
        __int128 qhi = (p18[d] - 1) / p10[d - 1];

        A032568_bn = 0;
        for (__int128 q = qlo; q <= qhi; ++q) {
            A032568_LO[0] = 0;
            A032568_HI[0] = 0;
            for (int i = 0; i < d; ++i) {
                __int128 c = p18[i] - q * p10[i];
                A032568_C[i] = c;
                __int128 m = 9 * c;
                A032568_LO[i + 1] = A032568_LO[i] + (m < 0 ? m : 0);
                A032568_HI[i + 1] = A032568_HI[i] + (m > 0 ? m : 0);
            }
            if (0 < -A032568_HI[d] || 0 > -A032568_LO[d])
                continue;
            A032568_curq = (uint64_t)q;
            A032568_dfs(d - 1, 0, 0);
        }

        if (A032568_bn > 1)
            qsort(A032568_buf, A032568_bn, sizeof(A032568_sol), A032568_cmp);

        for (size_t i = 0; i < A032568_bn; ++i) {
            if (nq == qcap) {
                size_t nc = qcap ? qcap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(qs, nc * sizeof(uint64_t));
                if (!t)
                    return (seq_t)0;
                qs = t;
                qcap = nc;
            }
            qs[nq++] = A032568_buf[i].q;
        }
    }

    return (seq_t)qs[n - 1];
}
