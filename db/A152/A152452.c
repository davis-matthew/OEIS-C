/*
 * A152452  Records in A152235.
 * https://oeis.org/A152452
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(n+1) = rad(tau(k)) for the least k with rad(tau(k))
 *            > a(n). The least such k always has squarefree tau(k) =
 *            d_1*d_2*... with the d_i pairwise coprime and decreasing, and k
 *            = 2^(d_1-1)*3^(d_2-1)*5^(d_3-1)*... So the code runs a pruned
 *            search over those factorizations. It compares k by...
 * Range:     u8 n <= 13, u16 n <= 41, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: full, pass, 87 terms through n = 87 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A152452_u128;

#define A152452_DMAX 1024
#define A152452_NB 40
#define A152452_MAXREC 300

static bool A152452_init_done = false;
static bool A152452_sqf[A152452_DMAX];
static unsigned A152452_pf[A152452_DMAX][5];
static unsigned A152452_pfc[A152452_DMAX];
static unsigned A152452_primes[A152452_DMAX];
static unsigned A152452_np = 0;
static long double A152452_logp[A152452_NB];
static bool A152452_used[A152452_DMAX];

static A152452_u128 A152452_M;
static long double A152452_best;
static A152452_u128 A152452_bestr;

static long double A152452_atanh_small(long double z)
{
    long double z2 = z * z, term = z, sum = 0.0L;
    int k;
    for (k = 1; k < 200; k += 2) {
        sum += term / (long double)k;
        term *= z2;
        if (term < 1e-30L) break;
    }
    return sum;
}

static long double A152452_ln(unsigned x)
{
    long double ln2 = 2.0L * A152452_atanh_small(1.0L / 3.0L);
    long double m = (long double)x;
    int k = 0;
    while (m >= 2.0L) { m /= 2.0L; k++; }
    return (long double)k * ln2 + 2.0L * A152452_atanh_small((m - 1.0L) / (m + 1.0L));
}

static void A152452_init(void)
{
    unsigned i, j;
    bool comp[A152452_DMAX];
    for (i = 0; i < A152452_DMAX; i++) {
        comp[i] = false; A152452_sqf[i] = true; A152452_pfc[i] = 0; A152452_used[i] = false;
    }
    for (i = 2; i < A152452_DMAX; i++) {
        if (comp[i]) continue;
        A152452_primes[A152452_np++] = i;
        for (j = i; j < A152452_DMAX; j += i) {
            if (j > i) comp[j] = true;
            if (A152452_pfc[j] < 5) A152452_pf[j][A152452_pfc[j]++] = i;
            if ((unsigned long)j % ((unsigned long)i * i) == 0) A152452_sqf[j] = false;
        }
    }
    for (i = 0; i < A152452_NB; i++) A152452_logp[i] = A152452_ln(A152452_primes[i]);
    A152452_init_done = true;
}

static unsigned A152452_bitlen(A152452_u128 x)
{
    unsigned b = 0;
    while (x) { b++; x >>= 1; }
    return b;
}

static void A152452_dfs(unsigned idx, unsigned maxd, long double lk, A152452_u128 r)
{
    unsigned i, d;
    if (r > A152452_M) {
        if (lk < A152452_best) { A152452_best = lk; A152452_bestr = r; }
        return;
    }
    if (idx >= A152452_NB || maxd < 2) return;
    {
        A152452_u128 ub = r;
        bool ok = false;
        for (i = 0; i < A152452_np && A152452_primes[i] <= maxd; i++) {
            unsigned q = A152452_primes[i];
            if (A152452_used[q]) continue;
            ub *= q;
            if (ub > A152452_M) { ok = true; break; }
        }
        if (!ok) return;
    }
    {
        A152452_u128 need = A152452_M / r + 1;
        unsigned bl = A152452_bitlen(need);
        long double lb = lk + (long double)(bl - 1) * A152452_logp[idx];
        if (lb >= A152452_best) return;
    }
    for (d = 2; d <= maxd; d++) {
        long double cost = lk + (long double)(d - 1) * A152452_logp[idx];
        bool clash = false;
        if (cost >= A152452_best) break;
        if (!A152452_sqf[d]) continue;
        for (i = 0; i < A152452_pfc[d]; i++)
            if (A152452_used[A152452_pf[d][i]]) { clash = true; break; }
        if (clash) continue;
        for (i = 0; i < A152452_pfc[d]; i++) A152452_used[A152452_pf[d][i]] = true;
        A152452_dfs(idx + 1, d - 1, cost, r * d);
        for (i = 0; i < A152452_pfc[d]; i++) A152452_used[A152452_pf[d][i]] = false;
    }
}

static A152452_u128 A152452_next(A152452_u128 M)
{
    A152452_u128 r = 1;
    unsigned ds[64], cnt = 0, i;
    long double cost = 0.0L;
    A152452_M = M;
    /* greedy initial solution: smallest primes until product exceeds M */
    for (i = 0; i < A152452_np && r <= M; i++) {
        r *= A152452_primes[i];
        ds[cnt++] = A152452_primes[i];
    }
    for (i = 0; i < cnt; i++)
        cost += (long double)(ds[cnt - 1 - i] - 1) * A152452_logp[i];
    A152452_best = cost;
    A152452_bestr = r;
    A152452_dfs(0, A152452_DMAX - 1, 0.0L, 1);
    return A152452_bestr;
}

static A152452_u128 A152452_rec[A152452_MAXREC];
static unsigned A152452_cnt = 0;

seq_t a(idx_t n)
{
    if (!A152452_init_done) A152452_init();
    if (A152452_cnt == 0) {
        A152452_rec[0] = 1;
        A152452_cnt = 1;
    }
    while (A152452_cnt < n && A152452_cnt < A152452_MAXREC) {
        A152452_rec[A152452_cnt] = A152452_next(A152452_rec[A152452_cnt - 1]);
        A152452_cnt++;
    }
    {
        idx_t i = n - 1;
        A152452_u128 v;
        seq_t res;
        if (i >= A152452_cnt) i = A152452_cnt - 1;
        v = A152452_rec[i];
        res = (seq_t)(uint64_t)(v >> 64);
        res = res * 4294967296ULL;
        res = res * 4294967296ULL;
        res = res + (seq_t)(uint64_t)v;
        return res;
    }
}
