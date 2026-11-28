/*
 * A152453  Where records occur in A152235.
 * https://oeis.org/A152453
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record position of rad(tau(m)). Found by search: a
 *            record position m = Prod p_i^e_i uses consecutive primes, has
 *            strictly decreasing exponents, and the values e_i+1 are
 *            squarefree and pairwise coprime. Every other m has a smaller m'
 *            with the same rad(tau). So the code lists these cand...
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 35, u128 n <= 71,
 *            big any n
 * Validated: full, pass, 87 terms through n = 87 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A152453_NPR 100

static uint32_t A152453_pr[A152453_NPR];
static bool A152453_inited = false;

static seq_t *A152453_cn = 0;
static unsigned __int128 *A152453_cr = 0;
static size_t A152453_cnt = 0, A152453_cap = 0;

static seq_t *A152453_rec = 0;
static size_t A152453_nrec = 0;

static seq_t A152453_L;
static bool A152453_unb = false;

static uint32_t A152453_used[256];
static int A152453_nused = 0;

static void A152453_init_primes(void)
{
    int c = 0;
    uint32_t x = 2;
    while (c < A152453_NPR) {
        bool ok = true;
        for (uint32_t d = 2; d * d <= x; d++)
            if (x % d == 0) { ok = false; break; }
        if (ok) A152453_pr[c++] = x;
        x++;
    }
}

static void A152453_add(seq_t n, unsigned __int128 r)
{
    if (A152453_cnt >= A152453_cap) {
        size_t nc = A152453_cap ? A152453_cap * 2 : 1024;
        if (A152453_cap == 0) {
            A152453_cn = mem_new(seq_t, nc);
            A152453_cr = mem_new(unsigned __int128, nc);
        } else {
            A152453_cn = mem_resize(seq_t, A152453_cn, nc);
            A152453_cr = mem_resize(unsigned __int128, A152453_cr, nc);
        }
        A152453_cap = nc;
    }
    A152453_cn[A152453_cnt] = n;
    A152453_cr[A152453_cnt] = r;
    A152453_cnt++;
}

/* m squarefree and coprime to all used primes; on success its primes are pushed */
static bool A152453_check_push(uint32_t m)
{
    uint32_t fs[32];
    int nf = 0;
    uint32_t x = m;
    for (uint32_t q = 2; q * q <= x; q++) {
        if (x % q == 0) {
            x /= q;
            if (x % q == 0) return false;
            fs[nf++] = q;
        }
    }
    if (x > 1) fs[nf++] = x;
    for (int i = 0; i < nf; i++)
        for (int k = 0; k < A152453_nused; k++)
            if (A152453_used[k] == fs[i]) return false;
    for (int i = 0; i < nf; i++) A152453_used[A152453_nused++] = fs[i];
    return true;
}

static int A152453_count_primes(uint32_t m)
{
    int nf = 0;
    uint32_t x = m;
    for (uint32_t q = 2; q * q <= x; q++)
        if (x % q == 0) { while (x % q == 0) x /= q; nf++; }
    if (x > 1) nf++;
    return nf;
}

static void A152453_dfs(int idx, seq_t cur, uint32_t prevE, unsigned __int128 r)
{
    A152453_add(cur, r);
    if (idx >= A152453_NPR) return;
    seq_t p = (seq_t)A152453_pr[idx];
    seq_t c = cur;
    for (uint32_t e = 1; e < prevE; e++) {
        seq_t nx = c * p;
        if (nx / p != c) break;
        if (!A152453_unb && nx > A152453_L) break;
        c = nx;
        uint32_t m = e + 1;
        if (A152453_nused > 200) continue;
        if (A152453_check_push(m)) {
            A152453_dfs(idx + 1, c, e, r * (unsigned __int128)m);
            A152453_nused -= A152453_count_primes(m);
        }
    }
}

static void A152453_build(void)
{
    A152453_cnt = 0;
    A152453_nused = 0;
    A152453_dfs(0, (seq_t)1, 1000000u, (unsigned __int128)1);

    size_t k = A152453_cnt;
    size_t *ix = (size_t *)mem_new(size_t, k + 1);
    for (size_t i = 0; i < k; i++) ix[i] = i;
    /* shell sort by candidate value */
    size_t gap = 1;
    while (gap < k / 3) gap = gap * 3 + 1;
    while (gap >= 1) {
        for (size_t i = gap; i < k; i++) {
            size_t t = ix[i];
            size_t j = i;
            while (j >= gap && A152453_cn[ix[j - gap]] > A152453_cn[t]) {
                ix[j] = ix[j - gap];
                j -= gap;
            }
            ix[j] = t;
        }
        if (gap == 1) break;
        gap /= 3;
    }
    if (A152453_rec) mem_free(A152453_rec);
    A152453_rec = mem_new(seq_t, k + 1);
    A152453_nrec = 0;
    unsigned __int128 best = 0;
    for (size_t i = 0; i < k; i++) {
        if (A152453_cr[ix[i]] > best) {
            best = A152453_cr[ix[i]];
            A152453_rec[A152453_nrec++] = A152453_cn[ix[i]];
        }
    }
    mem_free(ix);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!A152453_inited) {
        A152453_inited = true;
        A152453_init_primes();
        A152453_L = 16;
        A152453_unb = false;
        A152453_build();
    }
    for (;;) {
        if ((idx_t)A152453_nrec >= n) return A152453_rec[(size_t)(n - 1)];
        if (A152453_unb) return 0;
        seq_t nl = A152453_L * 256;
        if (nl / 256 != A152453_L) A152453_unb = true;
        else A152453_L = nl;
        A152453_build();
    }
}
