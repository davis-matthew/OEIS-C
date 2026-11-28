/*
 * A344472  Record values in A002324.
 * https://oeis.org/A344472
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A002324 = A000005(A230655(n+1)).
 *            Method: enumerate m = prod q_i^e_i over primes q_i == 1 (mod 3)
 *            with nonincreasing exponents, d(m) = prod (e_i+1). Keep the
 *            least log m for each d, then take the records of d (those d
 *            whose least m is below that of every larger d). The...
 * Range:     u8 n <= 23, u16 n <= 72, u32 n <= 203, u64 n <= 246,
 *            u128 n <= 246, big any n
 * Validated: full, pass, 246 terms through n = 246 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef unsigned __int128 A344472_u128;

struct A344472_ent {
    A344472_u128 d;
    double lm;
    int used;
};

static struct A344472_ent *A344472_tab = 0;
static size_t A344472_cap = 0, A344472_cnt = 0;
static double A344472_lq[400];
static int A344472_nq = 0;
static double A344472_L = 0;

static A344472_u128 *A344472_recs = 0;
static size_t A344472_nrecs = 0;
static double A344472_Lcur = 40.0;

static size_t A344472_hash(A344472_u128 d)
{
    uint64_t x = (uint64_t)d ^ ((uint64_t)(d >> 64) * 0x9E3779B97F4A7C15ULL);
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL; x ^= x >> 33;
    return (size_t)x;
}

static void A344472_insert(A344472_u128 d, double lm);

static void A344472_grow(void)
{
    struct A344472_ent *old = A344472_tab;
    size_t oc = A344472_cap;
    A344472_cap = oc ? oc * 2 : 1024;
    A344472_tab = (struct A344472_ent *)calloc(A344472_cap, sizeof(struct A344472_ent));
    A344472_cnt = 0;
    for (size_t i = 0; i < oc; i++)
        if (old[i].used) A344472_insert(old[i].d, old[i].lm);
    free(old);
}

static void A344472_insert(A344472_u128 d, double lm)
{
    if ((A344472_cnt + 1) * 2 > A344472_cap) A344472_grow();
    size_t mask = A344472_cap - 1;
    size_t h = A344472_hash(d) & mask;
    while (A344472_tab[h].used) {
        if (A344472_tab[h].d == d) {
            if (lm < A344472_tab[h].lm) A344472_tab[h].lm = lm;
            return;
        }
        h = (h + 1) & mask;
    }
    A344472_tab[h].used = 1;
    A344472_tab[h].d = d;
    A344472_tab[h].lm = lm;
    A344472_cnt++;
}

static void A344472_dfs(int i, int maxe, double lm, A344472_u128 d)
{
    A344472_insert(d, lm);
    if (i >= A344472_nq) return;
    for (int e = 1; e <= maxe; e++) {
        double nl = lm + e * A344472_lq[i];
        if (nl > A344472_L) break;
        A344472_dfs(i + 1, e, nl, d * (A344472_u128)(e + 1));
    }
}

static int A344472_cmp_desc(const void *x, const void *y)
{
    const struct A344472_ent *a = (const struct A344472_ent *)x;
    const struct A344472_ent *b = (const struct A344472_ent *)y;
    if (a->d < b->d) return 1;
    if (a->d > b->d) return -1;
    return 0;
}

static void A344472_init_primes(void)
{
    if (A344472_nq) return;
    for (int p = 7; p < 6000 && A344472_nq < 400; p++) {
        if (p % 3 != 1) continue;
        bool ok = true;
        for (int q = 2; q * q <= p; q++)
            if (p % q == 0) { ok = false; break; }
        if (ok) A344472_lq[A344472_nq++] = log((double)p);
    }
}

static void A344472_build(double L)
{
    A344472_init_primes();
    A344472_L = L;
    free(A344472_tab);
    A344472_tab = 0; A344472_cap = 0; A344472_cnt = 0;
    A344472_grow();
    A344472_dfs(0, 1000, 0.0, (A344472_u128)1);

    size_t k = 0;
    struct A344472_ent *arr = (struct A344472_ent *)malloc(A344472_cnt * sizeof(struct A344472_ent));
    for (size_t i = 0; i < A344472_cap; i++)
        if (A344472_tab[i].used) arr[k++] = A344472_tab[i];
    qsort(arr, k, sizeof(struct A344472_ent), A344472_cmp_desc);

    A344472_u128 *tmp = (A344472_u128 *)malloc((k + 1) * sizeof(A344472_u128));
    size_t r = 0;
    double minlm = 1e300;
    for (size_t i = 0; i < k; i++) {
        if (arr[i].lm < minlm) {
            minlm = arr[i].lm;
            tmp[r++] = arr[i].d;
        }
    }
    free(A344472_recs);
    A344472_recs = (A344472_u128 *)malloc((r + 1) * sizeof(A344472_u128));
    for (size_t i = 0; i < r; i++) A344472_recs[i] = tmp[r - 1 - i];
    A344472_nrecs = r;
    free(tmp);
    free(arr);
    free(A344472_tab);
    A344472_tab = 0; A344472_cap = 0; A344472_cnt = 0;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while ((idx_t)A344472_nrecs < n) {
        A344472_build(A344472_Lcur);
        if ((idx_t)A344472_nrecs >= n) break;
        A344472_Lcur *= 1.25;
    }
    A344472_u128 v = A344472_recs[n - 1];
    seq_t r = 0;
    for (int i = 127; i >= 0; i--) {
        r = r * 2;
        if ((v >> i) & 1) r = r + 1;
    }
    return r;
}
