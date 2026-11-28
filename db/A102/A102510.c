/*
 * A102510  If n is squarefree then A090705(A100112(n)) else n.
 * https://oeis.org/A102510
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = if n is squarefree then A090705(A100112(n)) else n;
 *            A090705 built by alternating queues of squarefree numbers with
 *            mu=+1 / mu=-1
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   isqrt, mem, mobius_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/isqrt.h"
#include "../utils/mobius_idx.h"
#include "../utils/mem.h"

static seq_t *A102510_cache = NULL;
static size_t A102510_len = 0, A102510_cap = 0;
static seq_t *A102510_evq = NULL;
static size_t A102510_eh = 0, A102510_et = 0, A102510_ec = 0;
static seq_t *A102510_odq = NULL;
static size_t A102510_oh = 0, A102510_ot = 0, A102510_oc = 0;
static idx_t A102510_checked = 0;

static void A102510_fill(bool want_even)
{
    while (want_even ? (A102510_eh == A102510_et) : (A102510_oh == A102510_ot)) {
        ++A102510_checked;
        int mu = mobius_idx(A102510_checked);
        if (mu == 1) {
            if (A102510_et == A102510_ec) {
                A102510_ec = A102510_ec ? A102510_ec * 2 : 4;
                A102510_evq = mem_resize(seq_t, A102510_evq, A102510_ec);
            }
            A102510_evq[A102510_et++] = (seq_t)A102510_checked;
        } else if (mu == -1) {
            if (A102510_ot == A102510_oc) {
                A102510_oc = A102510_oc ? A102510_oc * 2 : 4;
                A102510_odq = mem_resize(seq_t, A102510_odq, A102510_oc);
            }
            A102510_odq[A102510_ot++] = (seq_t)A102510_checked;
        }
    }
}

static seq_t A102510_perm(idx_t k)
{
    while (A102510_len < k) {
        idx_t pos = (idx_t)A102510_len + 1;
        bool we = (pos % 2 == 1);
        A102510_fill(we);
        seq_t val = we ? A102510_evq[A102510_eh++] : A102510_odq[A102510_oh++];
        if (A102510_len == A102510_cap) {
            A102510_cap = A102510_cap ? A102510_cap * 2 : 4;
            A102510_cache = mem_resize(seq_t, A102510_cache, A102510_cap);
        }
        A102510_cache[A102510_len++] = val;
    }
    return A102510_cache[k - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (mobius_idx(n) == 0) return (seq_t)n;
    idx_t s = isqrt(n);
    int64_t count = 0;
    for (idx_t k = 1; k <= s; ++k) {
        int mu = mobius_idx(k);
        if (mu == 0) continue;
        count += (int64_t)mu * (int64_t)(n / (k * k));
    }
    return A102510_perm((idx_t)count);
}
