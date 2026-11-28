/*
 * A391846  Numbers k such that 11*k = A048720(m, k) for some m, where A048720
 *          is carryless base-2 multiplication.
 * https://oeis.org/A391846
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search. k > 0 is a term iff clmul(m,k) = 11*k for some m in
 *            8..31 (the degree forces 8 <= m <= 31). The odd terms are found
 *            by a pruned depth-first search that builds k one bit at a time
 *            from the low end, while tracking the carry of 11*k and the set
 *            of m still possible. The terms with bit length...
 * Range:     u8 n <= 52, u16 n <= 1468, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A391846_MAXB 200

static uint8_t A391846_bits[A391846_MAXB + 32];
static uint32_t A391846_good[32][2];
static int A391846_tab_ready = 0;

static seq_t *A391846_odd = NULL;   /* odd terms */
static int *A391846_len = NULL;     /* their bit lengths */
static size_t A391846_cnt = 0, A391846_cap = 0;
static int A391846_L = 0;           /* odd terms with bitlen <= L are known */

static void A391846_init_tab(void)
{
    int w, idx;
    for (w = 0; w < 32; w++) {
        A391846_good[w][0] = A391846_good[w][1] = 0;
        for (idx = 0; idx < 24; idx++) {
            int m = 8 + idx, x = m & w, par = 0;
            while (x) { par ^= x & 1; x >>= 1; }
            A391846_good[w][par] |= (uint32_t)1 << idx;
        }
    }
    A391846_tab_ready = 1;
}

static int A391846_window(int p)
{
    int w = 0, i;
    for (i = 0; i < 5; i++)
        if (p - i >= 0 && A391846_bits[p - i])
            w |= 1 << i;
    return w;
}

static int A391846_ends_ok(int j, int carry, uint32_t alive)
{
    int p;
    for (p = j; p < j + 14; p++) {
        int s = A391846_bits[p] + A391846_bits[p - 1]
              + (p >= 3 ? A391846_bits[p - 3] : 0) + carry;
        int tb = s & 1;
        carry = s >> 1;
        alive &= A391846_good[A391846_window(p)][tb];
        if (!alive) return 0;
    }
    return carry == 0;
}

static void A391846_record(int j)
{
    seq_t v = 0;
    int i;
    if (A391846_cnt == A391846_cap) {
        size_t nc = A391846_cap ? 2 * A391846_cap : 256;
        if (A391846_odd == NULL) A391846_odd = mem_new(seq_t, nc);
        else A391846_odd = mem_resize(seq_t, A391846_odd, nc);
        A391846_len = (int *)realloc(A391846_len, nc * sizeof(int));
        A391846_cap = nc;
    }
    for (i = j - 1; i >= 0; i--) {
        v <<= 1;
        if (A391846_bits[i]) v |= 1;
    }
    A391846_odd[A391846_cnt] = v;
    A391846_len[A391846_cnt] = j;
    A391846_cnt++;
}

static void A391846_dfs(int j, int carry, uint32_t alive, int L)
{
    int bit;
    if (A391846_bits[j - 1] && A391846_ends_ok(j, carry, alive))
        A391846_record(j);
    if (j >= L) return;
    for (bit = 0; bit <= 1; bit++) {
        int s, tb, nc;
        uint32_t na;
        A391846_bits[j] = (uint8_t)bit;
        s = bit + A391846_bits[j - 1] + (j >= 3 ? A391846_bits[j - 3] : 0) + carry;
        tb = s & 1;
        nc = s >> 1;
        na = alive & A391846_good[A391846_window(j)][tb];
        if (na) A391846_dfs(j + 1, nc, na, L);
        A391846_bits[j] = 0;
    }
}

static void A391846_build(int L)
{
    int i;
    for (i = 0; i < A391846_MAXB + 32; i++) A391846_bits[i] = 0;
    A391846_cnt = 0;
    /* position 0: bit 1 (odd) */
    {
        int s = 1, tb = 1, nc = 0;
        uint32_t na;
        A391846_bits[0] = 1;
        na = A391846_good[A391846_window(0)][tb] & 0xFFFFFFu;
        (void)s;
        if (na) A391846_dfs(1, nc, na, L);
        A391846_bits[0] = 0;
    }
    A391846_L = L;
}

/* number of terms (including 0) with value < 2^B */
static idx_t A391846_count_below(int B)
{
    idx_t c = 1;
    size_t i;
    for (i = 0; i < A391846_cnt; i++)
        if (A391846_len[i] <= B)
            c += (idx_t)(B - A391846_len[i] + 1);
    return c;
}

seq_t a(idx_t n)
{
    int B, L;
    idx_t r;
    size_t i, m;
    seq_t *cand, res;

    if (n <= 1) return 0;
    if (!A391846_tab_ready) A391846_init_tab();

    L = A391846_L;
    if (L == 0) { L = 16; A391846_build(L); }
    while (A391846_count_below(L) < n && L < A391846_MAXB) {
        L += 8;
        if (L > A391846_MAXB) L = A391846_MAXB;
        A391846_build(L);
    }

    B = 1;
    while (A391846_count_below(B) < n) B++;
    r = n - A391846_count_below(B - 1);   /* 1-based rank among bitlen B */

    m = 0;
    for (i = 0; i < A391846_cnt; i++)
        if (A391846_len[i] <= B) m++;
    cand = mem_new(seq_t, m ? m : 1);
    m = 0;
    for (i = 0; i < A391846_cnt; i++)
        if (A391846_len[i] <= B) {
            seq_t v = A391846_odd[i] << (B - A391846_len[i]);
            size_t p = m;
            while (p > 0 && cand[p - 1] > v) { cand[p] = cand[p - 1]; p--; }
            cand[p] = v;
            m++;
        }
    res = cand[(size_t)(r - 1)];
    mem_free(cand);
    return res;
}
