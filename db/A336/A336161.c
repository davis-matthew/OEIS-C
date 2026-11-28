/*
 * A336161  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A087436(i) = A087436(j) and A335915(i) = A335915(j) for all i,
 *          j >= 1.
 * https://oeis.org/A336161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of the pairs [A087436(n),
 *            A335915(n)]: a(n) = 1 + (number of distinct pairs first seen
 *            before n), found by scanning n = 1,2,... with memoized state
 * Range:     u8 n <= 106, u16 n <= 5170, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t A336161_odd(idx_t x)
{
    if (x == 0) return 0;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

/* compute pair (A087436(n), A335915(n)) */
static void A336161_pair(idx_t n, seq_t *pc, seq_t *pf)
{
    seq_t cnt = 0;
    seq_t prod = 1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            seq_t f = 1;
            if (p != 2)
                f = (seq_t)A336161_odd(p - 1) * (seq_t)A336161_odd(p + 1);
            while (m % p == 0) {
                m /= p;
                if (p != 2) ++cnt;
                prod *= f;
            }
        }
    }
    if (m > 1) {
        if (m != 2) {
            ++cnt;
            prod *= (seq_t)A336161_odd(m - 1) * (seq_t)A336161_odd(m + 1);
        }
    }
    *pc = cnt;
    *pf = prod;
}

static idx_t *A336161_rg = NULL;
static size_t A336161_rgcap = 0;
static idx_t A336161_done = 0;
static seq_t *A336161_pa = NULL;
static seq_t *A336161_pb = NULL;
static size_t A336161_pcap = 0;
static size_t A336161_pn = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if ((size_t)n + 1 > A336161_rgcap) {
        size_t nc = ((size_t)n + 1) * 2;
        A336161_rg = (idx_t *)realloc(A336161_rg, nc * sizeof(idx_t));
        A336161_rgcap = nc;
    }
    for (idx_t i = A336161_done + 1; i <= n; ++i) {
        seq_t c, f;
        A336161_pair(i, &c, &f);
        size_t found = 0;
        for (size_t k = 0; k < A336161_pn; ++k) {
            if (A336161_pa[k] == c && A336161_pb[k] == f) {
                found = k + 1;
                break;
            }
        }
        if (!found) {
            if (A336161_pn + 1 > A336161_pcap) {
                size_t nc = A336161_pcap * 2 + 64;
                A336161_pa = mem_resize(seq_t, A336161_pa, nc);
                A336161_pb = mem_resize(seq_t, A336161_pb, nc);
                A336161_pcap = nc;
            }
            A336161_pa[A336161_pn] = c;
            A336161_pb[A336161_pn] = f;
            ++A336161_pn;
            found = A336161_pn;
        }
        A336161_rg[i] = (idx_t)found;
        A336161_done = i;
    }
    return (seq_t)A336161_rg[n];
}
