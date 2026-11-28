/*
 * A102085  Remove the least number of commas from A093086 and concatenate
 *          digits so as to always have a(n) < a(n+1).
 * https://oeis.org/A102085
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   greedy concatenation of the digit sequence of A093086
 *            (0,1,1,2,3,5,8,1,3,...): each a(n) takes the fewest next digits
 *            so that a(n) > a(n-1); a(0)=0
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 19, u64 n <= 38, u128 n <= 71,
 *            big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

static uint8_t *Q_dg = NULL;
static size_t Q_dn = 0, Q_dcap = 0, Q_nj = 0;

static size_t *Q_ps = NULL;   /* stripped start of each term */
static size_t *Q_pl = NULL;   /* stripped length of each term */
static size_t *Q_end = NULL;  /* raw end position of each term */
static size_t Q_cnt = 0, Q_tcap = 0;

static void Q_push(uint8_t d)
{
    if (Q_dn >= Q_dcap) {
        size_t nc = Q_dcap ? Q_dcap * 2 : 1024;
        uint8_t *nb = (uint8_t *)malloc(nc);
        if (Q_dg) { memcpy(nb, Q_dg, Q_dn); free(Q_dg); }
        Q_dg = nb;
        Q_dcap = nc;
    }
    Q_dg[Q_dn++] = d;
}

static void Q_need(size_t k)
{
    if (!Q_dg) {
        Q_push(0);
        Q_push(1);
        Q_nj = 0;
    }
    while (Q_dn < k) {
        int s = (int)Q_dg[Q_nj] + (int)Q_dg[Q_nj + 1];
        if (s < 10) Q_push((uint8_t)s);
        else { Q_push((uint8_t)(s / 10)); Q_push((uint8_t)(s % 10)); }
        Q_nj++;
    }
}

static void Q_addterm(size_t ps, size_t pl, size_t end)
{
    if (Q_cnt >= Q_tcap) {
        size_t nc = Q_tcap ? Q_tcap * 2 : 256;
        Q_ps = (size_t *)realloc(Q_ps, nc * sizeof(size_t));
        Q_pl = (size_t *)realloc(Q_pl, nc * sizeof(size_t));
        Q_end = (size_t *)realloc(Q_end, nc * sizeof(size_t));
        Q_tcap = nc;
    }
    Q_ps[Q_cnt] = ps;
    Q_pl[Q_cnt] = pl;
    Q_end[Q_cnt] = end;
    Q_cnt++;
}

seq_t a(idx_t n)
{
    if (Q_cnt == 0) {
        Q_need(2);
        Q_addterm(1, 0, 1); /* a(0) = 0, stripped is empty */
    }
    while (Q_cnt <= (size_t)n) {
        size_t pos = Q_end[Q_cnt - 1];
        size_t plen = Q_pl[Q_cnt - 1];
        size_t pstart = Q_ps[Q_cnt - 1];
        size_t L = plen > 1 ? plen : 1;
        for (;;) {
            Q_need(pos + L + 1);
            size_t s = pos, l = L;
            while (l > 0 && Q_dg[s] == 0) { s++; l--; }
            bool gt;
            if (l > plen) gt = true;
            else if (l < plen) gt = false;
            else gt = (l > 0) && memcmp(Q_dg + s, Q_dg + pstart, l) > 0;
            if (gt) {
                Q_addterm(s, l, pos + L);
                break;
            }
            L++;
        }
    }
    seq_t v = 0;
    size_t s = Q_ps[n], l = Q_pl[n];
    for (size_t i = 0; i < l; i++) {
        v = v * 10 + (seq_t)Q_dg[s + i];
    }
    return v;
}
