/*
 * A255092  Least prime p such that p+n is product of (n+1) primes (with
 *          multiplicity).
 * https://oeis.org/A255092
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   search over m = product of n+1 primes (none dividing n) in
 *            increasing order of m; a(n) = m - n for the first such m with m
 *            - n prime; a(0) = 2
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 17, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u64, mulmod_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mulmod_seq.h"

#define A255092_NSMAX 1000

typedef struct { double lr; uint32_t off; uint32_t j; } A255092_cand_t;

static int A255092_inited = 0, A255092_big = 0, A255092_w = 0;
static uint32_t A255092_r[A255092_NSMAX];
static int A255092_ns = 0;

/* per-call search state */
static uint32_t *A255092_P;
static double *A255092_lp;
static size_t A255092_np;
static uint64_t A255092_q0, A255092_n;
static double A255092_logB, A255092_low;
static uint32_t A255092_maxd;
static uint32_t *A255092_res, *A255092_tw, *A255092_nmod, *A255092_stack;
static int A255092_usesieve;
static A255092_cand_t *A255092_c;
static size_t A255092_cn, A255092_ccap;
static uint32_t *A255092_pool;
static size_t A255092_pn, A255092_pcap;

static void A255092_init(void)
{
    seq_t x = 1;
    int b = 0;
    while (b < 200) { x *= 2; b++; if (x == 0) break; }
    A255092_big = (x != 0);
    A255092_w = b;
    {
        const uint32_t S = 8000;
        unsigned char *comp = (unsigned char *)calloc(S + 1, 1);
        uint32_t i, j;
        for (i = 2; i * i <= S; i++)
            if (!comp[i]) for (j = i * i; j <= S; j += i) comp[j] = 1;
        A255092_ns = 0;
        for (i = 2; i <= S && A255092_ns < A255092_NSMAX; i++)
            if (!comp[i]) A255092_r[A255092_ns++] = i;
        free(comp);
    }
    A255092_inited = 1;
}

static seq_t A255092_mm(seq_t a, seq_t b, seq_t m)
{
    if (A255092_big) return a * b % m;
    return mulmod_seq(a, b, m);
}

static seq_t A255092_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if (e % 2 == 1) r = A255092_mm(r, b, m);
        e /= 2;
        if (e > 0) b = A255092_mm(b, b, m);
    }
    return r;
}

static bool A255092_isprime(seq_t x)
{
    static const int bs[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int i, s, t;
    seq_t d;
    if (!A255092_big && A255092_w <= 64) return is_prime_u64((uint64_t)x);
    if (x < 2) return false;
    for (i = 0; i < 12; i++) {
        if (x == (seq_t)bs[i]) return true;
        if (x % (seq_t)bs[i] == 0) return false;
    }
    d = x - 1;
    s = 0;
    while (d % 2 == 0) { d /= 2; s++; }
    for (i = 0; i < 12; i++) {
        seq_t y = A255092_powm((seq_t)bs[i], d, x);
        bool comp = true;
        if (y == 1 || y == x - 1) continue;
        for (t = 1; t < s; t++) {
            y = A255092_mm(y, y, x);
            if (y == x - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static void A255092_dfs(size_t start, uint32_t j, double lr)
{
    size_t i;
    int k, NS = A255092_ns;
    if (lr > A255092_low) {
        bool ok = true;
        if (A255092_usesieve) {
            const uint32_t *tw = A255092_tw + (size_t)j * NS;
            const uint32_t *rs = A255092_res + (size_t)j * NS;
            for (k = 0; k < NS; k++) {
                uint32_t mr = (uint32_t)((uint64_t)tw[k] * rs[k] % A255092_r[k]);
                if (mr == A255092_nmod[k]) { ok = false; break; }
            }
        }
        if (ok) {
            uint32_t t;
            if (A255092_cn == A255092_ccap) {
                A255092_ccap = A255092_ccap ? 2 * A255092_ccap : 256;
                A255092_c = (A255092_cand_t *)realloc(A255092_c, A255092_ccap * sizeof(A255092_cand_t));
            }
            while (A255092_pn + j > A255092_pcap) {
                A255092_pcap = A255092_pcap ? 2 * A255092_pcap : 1024;
                A255092_pool = (uint32_t *)realloc(A255092_pool, A255092_pcap * sizeof(uint32_t));
            }
            A255092_c[A255092_cn].lr = lr;
            A255092_c[A255092_cn].off = (uint32_t)A255092_pn;
            A255092_c[A255092_cn].j = j;
            A255092_cn++;
            for (t = 0; t < j; t++) A255092_pool[A255092_pn++] = A255092_stack[t];
        }
    }
    if (j >= A255092_maxd) return;
    for (i = start; i < A255092_np; i++) {
        double nlr = lr + A255092_lp[i];
        uint32_t p = A255092_P[i];
        if (nlr > A255092_logB) break;
        if (A255092_usesieve) {
            const uint32_t *rs = A255092_res + (size_t)j * NS;
            uint32_t *rn = A255092_res + (size_t)(j + 1) * NS;
            for (k = 0; k < NS; k++) {
                uint32_t r = A255092_r[k];
                rn[k] = (uint32_t)((uint64_t)rs[k] * (p % r) % r);
            }
        }
        A255092_stack[j] = p;
        A255092_dfs(i, j + 1, nlr);
    }
}

static int A255092_cmp(const void *x, const void *y)
{
    double a1 = ((const A255092_cand_t *)x)->lr, b1 = ((const A255092_cand_t *)y)->lr;
    return (a1 < b1) ? -1 : (a1 > b1) ? 1 : 0;
}

seq_t a(idx_t n)
{
    uint64_t q0;
    double l2base;
    int rnd, k, NS;
    if (n == 0) return (seq_t)2;
    if (!A255092_inited) A255092_init();
    NS = A255092_ns;

    q0 = 2;
    for (k = 0; k < NS; k++)
        if (n % A255092_r[k] != 0) { q0 = A255092_r[k]; break; }

    l2base = (double)(n + 1) * log2((double)q0);
    if (!A255092_big && l2base > (double)A255092_w + 0.5) return (seq_t)0;

    A255092_q0 = q0;
    A255092_n = n;
    A255092_usesieve = (l2base >= 40.0);

    for (rnd = 1; rnd < 40; rnd++) {
        uint64_t lim = q0 << rnd;
        unsigned char *comp;
        uint64_t i, jj;
        size_t cnt = 0, ci;
        bool found = false;
        double bestlr = 0;
        seq_t best = 0, bestm = 0;
        int giveup = 0;

        A255092_logB = log(2.0) * rnd;
        A255092_low = (rnd == 1) ? -1.0 : log(2.0) * (rnd - 1) - 1e-6;

        comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        for (i = 2; i * i <= lim; i++)
            if (!comp[i]) for (jj = i * i; jj <= lim; jj += i) comp[jj] = 1;
        for (i = q0 + 1; i <= lim; i++) if (!comp[i] && n % i != 0) cnt++;
        A255092_P = (uint32_t *)malloc((cnt + 1) * sizeof(uint32_t));
        A255092_lp = (double *)malloc((cnt + 1) * sizeof(double));
        cnt = 0;
        for (i = q0 + 1; i <= lim; i++)
            if (!comp[i] && n % i != 0) {
                A255092_P[cnt] = (uint32_t)i;
                A255092_lp[cnt] = log((double)i / (double)q0);
                cnt++;
            }
        free(comp);
        A255092_np = cnt;

        if (cnt == 0) A255092_maxd = 0;
        else {
            double md = floor(A255092_logB / A255092_lp[0]) + 1.0;
            A255092_maxd = (md > (double)(n + 1)) ? (uint32_t)(n + 1) : (uint32_t)md;
        }

        A255092_stack = (uint32_t *)malloc((A255092_maxd + 1) * sizeof(uint32_t));
        A255092_res = A255092_tw = A255092_nmod = 0;
        if (A255092_usesieve) {
            uint32_t d;
            A255092_res = (uint32_t *)malloc((size_t)(A255092_maxd + 1) * NS * sizeof(uint32_t));
            A255092_tw = (uint32_t *)malloc((size_t)(A255092_maxd + 1) * NS * sizeof(uint32_t));
            A255092_nmod = (uint32_t *)malloc((size_t)NS * sizeof(uint32_t));
            for (k = 0; k < NS; k++) {
                uint32_t r = A255092_r[k];
                uint64_t e = n + 1 - A255092_maxd, bb = q0 % r, rr = 1 % r;
                while (e) { if (e & 1) rr = rr * bb % r; bb = bb * bb % r; e >>= 1; }
                A255092_tw[(size_t)A255092_maxd * NS + k] = (uint32_t)rr;
                A255092_res[k] = 1 % r;
                A255092_nmod[k] = (uint32_t)(n % r);
            }
            for (d = A255092_maxd; d > 0; d--)
                for (k = 0; k < NS; k++)
                    A255092_tw[(size_t)(d - 1) * NS + k] =
                        (uint32_t)((uint64_t)A255092_tw[(size_t)d * NS + k] * (q0 % A255092_r[k]) % A255092_r[k]);
        }

        A255092_c = 0; A255092_cn = 0; A255092_ccap = 0;
        A255092_pool = 0; A255092_pn = 0; A255092_pcap = 0;
        A255092_dfs(0, 0, 0.0);

        if (A255092_cn > 1)
            qsort(A255092_c, A255092_cn, sizeof(A255092_cand_t), A255092_cmp);

        for (ci = 0; ci < A255092_cn; ci++) {
            A255092_cand_t c = A255092_c[ci];
            seq_t m = 1, base = (seq_t)q0, p;
            uint64_t e = n + 1 - c.j;
            uint32_t t;
            if (found && c.lr > bestlr + 1e-9) break;
            if (!A255092_big) {
                double l2 = l2base + c.lr / log(2.0);
                if (l2 > (double)A255092_w + 0.5) { if (!found) giveup = 1; break; }
            }
            while (e) {
                if (e & 1) m *= base;
                e >>= 1;
                if (e) base *= base;
            }
            for (t = 0; t < c.j; t++) m *= (seq_t)A255092_pool[c.off + t];
            p = m - (seq_t)n;
            if (A255092_isprime(p)) {
                if (!found || m < bestm) { best = p; bestm = m; }
                if (!found) bestlr = c.lr;
                found = true;
            }
        }

        free(A255092_P); free(A255092_lp); free(A255092_stack);
        free(A255092_res); free(A255092_tw); free(A255092_nmod);
        free(A255092_c); free(A255092_pool);
        A255092_P = 0; A255092_lp = 0; A255092_stack = 0;
        A255092_res = A255092_tw = A255092_nmod = 0;
        A255092_c = 0; A255092_pool = 0;

        if (giveup) return (seq_t)0;
        if (found && bestlr + 1e-9 <= A255092_logB) return best;
    }
    return (seq_t)0;
}
