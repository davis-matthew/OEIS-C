/*
 * A358253  Numbers with a record number of non-unitary square divisors.
 * https://oeis.org/A358253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed formula. A056626(m) = prod(floor(e_i/2)+1)
 *            - 2^(number of even e_i) for m = prod p_i^e_i. For a bound B, a
 *            dynamic program over the primes 2,3,5,... builds every product m
 *            <= B whose exponents are 0 or >= 2 (an exponent of 1 never
 *            helps). Partial products that are dominated a...
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 36, u64 n <= 98, u128 n <= 223,
 *            big any n
 * Validated: full, pass, 283 terms through n = 283 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static uint64_t r_pr[64];
static int r_init = 0;
static seq_t r_B;
static int r_at_max = 0;
static int r_done = 0;

static seq_t *r_recs = 0;
static size_t r_cnt = 0;

static const seq_t *g_m = 0;
static int r_cmp(const void *x, const void *y)
{
    uint32_t i = *(const uint32_t *)x, j = *(const uint32_t *)y;
    if (g_m[i] < g_m[j]) return -1;
    if (g_m[j] < g_m[i]) return 1;
    return 0;
}

/* sort states by m and drop dominated ones; result stays sorted by m */
static void r_prune(seq_t **pm, uint64_t **pT, unsigned char **pr, size_t *pn)
{
    size_t n = *pn, i, k = 0;
    seq_t *m = *pm;
    uint64_t *T = *pT;
    unsigned char *r = *pr;
    uint32_t *ix = (uint32_t *)malloc((n ? n : 1) * sizeof(uint32_t));
    for (i = 0; i < n; i++) ix[i] = (uint32_t)i;
    g_m = m;
    qsort(ix, n, sizeof(uint32_t), r_cmp);

    seq_t *om = mem_new(seq_t, n ? n : 1);
    uint64_t *oT = (uint64_t *)malloc((n ? n : 1) * sizeof(uint64_t));
    unsigned char *orr = (unsigned char *)malloc(n ? n : 1);
    uint64_t best[66];
    for (i = 0; i < 66; i++) best[i] = 0;

    for (i = 0; i < n; i++) {
        uint32_t s = ix[i];
        unsigned rr = r[s];
        uint64_t mx = 0;
        for (unsigned q = 0; q <= rr; q++)
            if (best[q] > mx) mx = best[q];
        if (T[s] > mx) {
            om[k] = m[s];
            oT[k] = T[s];
            orr[k] = r[s];
            k++;
            best[rr] = T[s];
        }
    }
    free(ix);
    mem_free(m);
    free(T);
    free(r);
    *pm = om;
    *pT = oT;
    *pr = orr;
    *pn = k;
}

static void r_round(void)
{
    seq_t B = r_B;
    size_t cn = 1, i;
    seq_t *cm = mem_new(seq_t, 1);
    uint64_t *cT = (uint64_t *)malloc(sizeof(uint64_t));
    unsigned char *cr = (unsigned char *)malloc(1);
    cm[0] = 1;
    cT[0] = 1;
    cr[0] = 0;

    for (int pi = 0; pi < 64; pi++) {
        uint64_t q = r_pr[pi];
        if (B / (idx_t)q < (idx_t)q) break;   /* q^2 > B: no further prime usable */
        seq_t p = (seq_t)q;

        size_t nn = 0;
        for (i = 0; i < cn; i++) {
            nn++;
            seq_t lim = B / cm[i];
            seq_t pe = p * p;
            while (pe <= lim) {
                nn++;
                if (pe > lim / p) break;
                pe = pe * p;
            }
        }
        seq_t *nm = mem_new(seq_t, nn);
        uint64_t *nT = (uint64_t *)malloc(nn * sizeof(uint64_t));
        unsigned char *nr = (unsigned char *)malloc(nn);
        size_t k = 0;
        for (i = 0; i < cn; i++) {
            nm[k] = cm[i]; nT[k] = cT[i]; nr[k] = cr[i]; k++;
            seq_t lim = B / cm[i];
            seq_t pe = p * p;
            unsigned e = 2;
            while (pe <= lim) {
                nm[k] = cm[i] * pe;
                nT[k] = cT[i] * (uint64_t)(e / 2 + 1);
                nr[k] = (unsigned char)(cr[i] + ((e & 1) ? 0 : 1));
                k++;
                if (pe > lim / p) break;
                pe = pe * p;
                e++;
            }
        }
        mem_free(cm);
        free(cT);
        free(cr);
        cm = nm; cT = nT; cr = nr; cn = k;
        r_prune(&cm, &cT, &cr, &cn);
    }

    /* cm is sorted ascending; extract records */
    seq_t *tmp = mem_new(seq_t, cn ? cn : 1);
    size_t tc = 0;
    int have = 0;
    uint64_t maxf = 0;
    for (i = 0; i < cn; i++) {
        uint64_t f = cT[i] - ((uint64_t)1 << cr[i]);
        if (!have || f > maxf) {
            have = 1;
            maxf = f;
            tmp[tc++] = cm[i];
        }
    }
    if (r_recs) mem_free(r_recs);
    r_recs = tmp;
    r_cnt = tc;

    mem_free(cm);
    free(cT);
    free(cr);
}

seq_t a(idx_t n)
{
    if (!r_init) {
        r_init = 1;
        int c = 0;
        for (uint64_t x = 2; c < 64; x++) {
            int pr = 1;
            for (uint64_t d = 2; d * d <= x; d++)
                if (x % d == 0) { pr = 0; break; }
            if (pr) r_pr[c++] = x;
        }
        r_B = (seq_t)1;
        for (int k = 0; k < 16; k++) {
            seq_t nb = r_B + r_B;
            if (nb <= r_B) { r_B = (seq_t)0 - 1; r_at_max = 1; break; }
            r_B = nb;
        }
    }
    if (n == 0) return 0;
    while (r_cnt < (size_t)n && !r_done) {
        r_round();
        if (r_cnt >= (size_t)n) break;
        if (r_at_max) { r_done = 1; break; }
        for (int k = 0; k < 16; k++) {
            seq_t nb = r_B + r_B;
            if (nb <= r_B) { r_B = (seq_t)0 - 1; r_at_max = 1; break; }
            r_B = nb;
        }
    }
    if (r_cnt >= (size_t)n) return r_recs[n - 1];
    return 0;
}
