/*
 * A300914  Records in A045763.
 * https://oeis.org/A300914
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A045763(k) = k + 1 - d(k) - phi(k);
 *            found by a search over k (wheel mod 510510), skipping any k
 *            whose bound on phi(k)/k shows it cannot set a new record, then
 *            factoring the rest exactly
 * Range:     u8 n <= 45, u16 n <= 331, u32 n <= 1735, u64 n <= 1735,
 *            u128 n <= 1735, big any n
 * Validated: full, pass, 1735 terms through n = 1735 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define WHEEL 510510u
static const uint32_t SP[7] = {2, 3, 5, 7, 11, 13, 17};

static uint32_t *grp_res = NULL;
static uint32_t grp_off[129];
static double grp_P[128];
static uint64_t grp_s0[128];

static uint32_t *pr = NULL;
static size_t npr = 0;

static uint64_t *recs = NULL;
static size_t rcount = 0, rcap = 0;
static int64_t curM = -1;
static uint64_t next_period = 0;
static int inited = 0;

typedef struct { uint64_t n; int64_t v; } cand_t;
static cand_t *cands = NULL;
static size_t ccount = 0, ccap = 0;

static int cmp_cand(const void *x, const void *y)
{
    const cand_t *p = (const cand_t *)x, *q = (const cand_t *)y;
    if (p->n < q->n) return -1;
    if (p->n > q->n) return 1;
    return 0;
}

static void push_rec(uint64_t v)
{
    if (rcount == rcap) {
        rcap = rcap ? rcap * 2 : 1024;
        recs = (uint64_t *)realloc(recs, rcap * sizeof(uint64_t));
    }
    recs[rcount++] = v;
}

static void push_cand(uint64_t n, int64_t v)
{
    if (ccount == ccap) {
        ccap = ccap ? ccap * 2 : 1024;
        cands = (cand_t *)realloc(cands, ccap * sizeof(cand_t));
    }
    cands[ccount].n = n;
    cands[ccount].v = v;
    ccount++;
}

static void init_all(void)
{
    size_t L = (size_t)1 << 20, i, j;
    unsigned char *c = (unsigned char *)calloc(L + 1, 1);
    size_t cnt = 0;
    for (i = 2; i <= L; i++) {
        if (!c[i]) {
            cnt++;
            for (j = i * i; j <= L; j += i) c[j] = 1;
        }
    }
    pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    npr = 0;
    for (i = 2; i <= L; i++) if (!c[i]) pr[npr++] = (uint32_t)i;
    free(c);

    unsigned char *mk = (unsigned char *)malloc(WHEEL);
    uint32_t counts[128];
    int m, b;
    for (m = 0; m < 128; m++) counts[m] = 0;
    for (i = 0; i < WHEEL; i++) {
        int mm = 0;
        for (b = 0; b < 7; b++) if (i % SP[b] == 0) mm |= 1 << b;
        mk[i] = (unsigned char)mm;
        counts[mm]++;
    }
    grp_off[0] = 0;
    for (m = 0; m < 128; m++) grp_off[m + 1] = grp_off[m] + counts[m];
    grp_res = (uint32_t *)malloc(WHEEL * sizeof(uint32_t));
    {
        uint32_t pos[128];
        for (m = 0; m < 128; m++) pos[m] = grp_off[m];
        for (i = 0; i < WHEEL; i++) grp_res[pos[mk[i]]++] = (uint32_t)i;
    }
    free(mk);
    for (m = 0; m < 128; m++) {
        double P = 1.0;
        uint64_t s0 = 1;
        for (b = 0; b < 7; b++) if (m & (1 << b)) {
            P *= 1.0 - 1.0 / (double)SP[b];
            s0 *= SP[b];
        }
        grp_P[m] = P;
        grp_s0[m] = s0;
    }

    push_rec(0);          /* a(1) of A045763 = 0 */
    curM = 0;
    next_period = 0;
    inited = 1;
}

/* exact A045763(n) if it exceeds M, else -1 (n >= 2) */
static int64_t eval_bounded(uint64_t n, int mask, int64_t M)
{
    uint64_t m = n, phi_s = 1, d_s = 1;
    int b;
    for (b = 0; b < 7; b++) if (mask & (1 << b)) {
        uint64_t p = SP[b], pp = 1, e = 0;
        while (m % p == 0) { m /= p; pp *= p; e++; }
        phi_s *= (pp / p) * (p - 1);
        d_s *= e + 1;
    }
    size_t j = 7;  /* pr[7] == 19 */
    for (;;) {
        if (j >= npr) {               /* unreachable for practical n */
            if (m > 1) { phi_s *= m - 1; d_s *= 2; }
            break;
        }
        uint64_t p = pr[j];
        if (p * p > m) {
            if (m > 1) { phi_s *= m - 1; d_s *= 2; }
            break;
        }
        {
            uint64_t prod = 1;
            double f = 1.0;
            size_t t = j;
            while (t < npr && prod * (uint64_t)pr[t] <= m) {
                prod *= pr[t];
                f *= 1.0 - 1.0 / (double)pr[t];
                t++;
            }
            double B = (double)n - 1.0 - (double)phi_s * (double)m * f * (1.0 - 1e-12);
            if (B < (double)M + 0.5) return -1;
        }
        if (m % p == 0) {
            uint64_t pp = 1, e = 0;
            while (m % p == 0) { m /= p; pp *= p; e++; }
            phi_s *= (pp / p) * (p - 1);
            d_s *= e + 1;
        }
        j++;
    }
    int64_t v = (int64_t)n + 1 - (int64_t)d_s - (int64_t)phi_s;
    return v > M ? v : -1;
}

static void process_period(uint64_t k)
{
    uint64_t base = k * (uint64_t)WHEEL;
    uint64_t hi = base + WHEEL;
    int64_t M0 = curM;
    int mask;
    size_t i;
    ccount = 0;
    for (mask = 0; mask < 128; mask++) {
        if (grp_off[mask + 1] == grp_off[mask]) continue;
        uint64_t X = hi / grp_s0[mask];
        uint64_t prod = 1;
        double f = 1.0;
        size_t t = 7;
        while (t < npr && prod * (uint64_t)pr[t] <= X) {
            prod *= pr[t];
            f *= 1.0 - 1.0 / (double)pr[t];
            t++;
        }
        double B = (double)hi - 1.0 - (double)hi * grp_P[mask] * f * (1.0 - 1e-12);
        if (B < (double)M0 + 0.5) continue;
        for (i = grp_off[mask]; i < grp_off[mask + 1]; i++) {
            uint64_t n = base + grp_res[i];
            if (n < 2) continue;
            int64_t v = eval_bounded(n, mask, M0);
            if (v >= 0) push_cand(n, v);
        }
    }
    if (ccount > 1) qsort(cands, ccount, sizeof(cand_t), cmp_cand);
    for (i = 0; i < ccount; i++) {
        if (cands[i].v > curM) {
            curM = cands[i].v;
            push_rec((uint64_t)cands[i].v);
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (!inited) init_all();
    while ((idx_t)rcount < n) process_period(next_period++);
    return (seq_t)recs[(size_t)(n - 1)];
}
