/*
 * A274568  Irregular triangle read by rows in which the n-th row (n>1) lists
 *          distinct "factors" of n for the sieve described in A262775.
 * https://oeis.org/A274568
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   Row r (r>=0, row 1 is the single term 0) lists the terms
 *            A262775(k+1) with r == A262775(k) (mod A262775(k+1)); a(n) is
 *            the n-th term of the flattened rows (computed by sieve/search)
 * Range:     u8 n <= 419, u16 n <= 20630, u32 n <= 20630, u64 n <= 20630,
 *            u128 n <= 20630, big any n
 * Validated: full, pass, 20630 terms through n = 20630 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A274568_t = NULL;
static idx_t A274568_tcap = 0;
static idx_t A274568_tlen = 0;

static seq_t *A274568_o = NULL;
static idx_t A274568_ocap = 0;
static idx_t A274568_olen = 0;
static idx_t A274568_row = 0;

static void A274568_push_term(seq_t v)
{
    if (A274568_tlen >= A274568_tcap) {
        idx_t nc = A274568_tcap ? A274568_tcap * 2 : 16;
        seq_t *p = mem_resize(seq_t, A274568_t, nc);
        if (!p) abort();
        A274568_t = p;
        A274568_tcap = nc;
    }
    A274568_t[A274568_tlen++] = v;
}

static void A274568_push_out(seq_t v)
{
    if (A274568_olen >= A274568_ocap) {
        idx_t nc = A274568_ocap ? A274568_ocap * 2 : 16;
        seq_t *p = mem_resize(seq_t, A274568_o, nc);
        if (!p) abort();
        A274568_o = p;
        A274568_ocap = nc;
    }
    A274568_o[A274568_olen++] = v;
}

/* extend sifted terms until the last one exceeds r */
static void A274568_extend(seq_t r)
{
    if (A274568_tlen == 0) {
        A274568_push_term((seq_t)0);
        A274568_push_term((seq_t)2);
    }
    while (!(A274568_t[A274568_tlen - 1] > r)) {
        idx_t j = A274568_tlen;
        seq_t cand = A274568_t[j - 1] + 1;
        for (;;) {
            bool ok = true;
            for (idx_t k = 1; k < j; ++k) {
                if (cand % A274568_t[k] == A274568_t[k - 1]) { ok = false; break; }
            }
            if (ok) break;
            cand = cand + 1;
        }
        A274568_push_term(cand);
    }
}

seq_t a(idx_t n)
{
    while (A274568_olen <= n) {
        idx_t r = A274568_row;
        seq_t rs = (seq_t)r;
        if (r == 1) {
            A274568_push_out((seq_t)0);
        } else {
            A274568_extend(rs);
            for (idx_t k = 0; k + 1 < A274568_tlen; ++k) {
                if (A274568_t[k] > rs) break;
                if (rs % A274568_t[k + 1] == A274568_t[k])
                    A274568_push_out(A274568_t[k + 1]);
            }
        }
        A274568_row++;
    }
    return A274568_o[n];
}
