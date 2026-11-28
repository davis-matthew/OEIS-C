/*
 * A351695  Records in A351532.
 * https://oeis.org/A351695
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th record value of A351532, found by a search. Let A(m)
 *            = A351532(m). Substituting x = m-i, y = m-j gives (3x-m)(3y-m) =
 *            m^2. So A(m) counts the divisors u of m^2 with m/2 < u < 2m, u
 *            == -m (mod 3) and m^2/u == -m (mod 3). If 3 | m, with t = m/3:
 *            A(m) = #{d | t^2 : t/2 < d < 2t}. If 3 do...
 * Range:     u8 n <= 23, u16 n <= 39, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static const uint64_t A351695_P[15] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};

static uint64_t *A351695_cand = 0;
static size_t A351695_nc = 0, A351695_capc = 0;
static int A351695_e[15];
static uint64_t A351695_B = 0, A351695_Bprev = 0, A351695_R0 = 0;

static uint64_t *A351695_rec = 0;
static size_t A351695_nrec = 0, A351695_reccap = 0;

static uint64_t A351695_ub(const int *e)
{
    int adj[15];
    uint64_t D = 1, best;
    int i;
    for (i = 0; i < 15; i++) {
        adj[i] = e[i];
        if (i == 1 && e[1] > 0) adj[i]--;
        D *= (uint64_t)(2 * adj[i] + 1);
    }
    best = D;
    for (i = 0; i < 15; i++) {
        if (adj[i] > 0) {
            uint64_t k = (i < 2) ? 2 : 1;
            uint64_t c = D / (uint64_t)(2 * adj[i] + 1) * k;
            if (c < best) best = c;
        }
    }
    return best;
}

static void A351695_push(uint64_t m)
{
    if (A351695_nc == A351695_capc) {
        A351695_capc = A351695_capc ? A351695_capc * 2 : 4096;
        A351695_cand = (uint64_t *)realloc(A351695_cand, A351695_capc * sizeof(uint64_t));
    }
    A351695_cand[A351695_nc++] = m;
}

static void A351695_dfs(uint64_t m, int j0)
{
    int j;
    if (m > A351695_Bprev && A351695_ub(A351695_e) > A351695_R0)
        A351695_push(m);
    for (j = j0; j < 15; j++) {
        if (A351695_P[j] > A351695_B / m) break;
        A351695_e[j]++;
        A351695_dfs(m * A351695_P[j], j);
        A351695_e[j]--;
    }
}

static int A351695_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

static size_t A351695_gen(uint64_t *out, const uint64_t *pr, const int *ex, int cnt, uint64_t lim)
{
    size_t n = 1;
    int g, k;
    out[0] = 1;
    for (g = 0; g < cnt; g++) {
        size_t n0 = n, s;
        for (s = 0; s < n0; s++) {
            uint64_t y = out[s];
            for (k = 1; k <= 2 * ex[g]; k++) {
                y *= pr[g];
                if (y >= lim) break;
                out[n++] = y;
            }
        }
    }
    return n;
}

static size_t A351695_lower(const uint64_t *arr, size_t len, uint64_t d1, uint64_t t, int hi)
{
    /* hi==0: first idx with 2*d1*arr[idx] > t; hi==1: first idx with d1*arr[idx] >= 2t */
    size_t lo = 0, up = len;
    while (lo < up) {
        size_t mid = (lo + up) / 2;
        unsigned __int128 p = (unsigned __int128)d1 * arr[mid];
        bool ok = hi ? (p >= (unsigned __int128)2 * t) : (2 * p > (unsigned __int128)t);
        if (ok) up = mid; else lo = mid + 1;
    }
    return lo;
}

static uint64_t A351695_exact(uint64_t m)
{
    uint64_t t, r, lim;
    uint64_t pr1[15], pr2[15];
    int ex1[15], ex2[15], c1 = 0, c2 = 0, i;
    uint64_t s1 = 1, s2 = 1, x;
    uint64_t *L1, *L2, *La, *Lb;
    size_t n1, n2, na = 0, nb = 0, q;
    uint64_t count = 0;

    if (m % 3 == 0) { t = m / 3; r = 0; } else { t = m; r = (3 - m % 3) % 3; }
    lim = 2 * t;
    x = t;
    for (i = 0; i < 15; i++) {
        int a = 0;
        while (x % A351695_P[i] == 0) { x /= A351695_P[i]; a++; }
        if (a == 0) continue;
        if (s1 <= s2) { pr1[c1] = A351695_P[i]; ex1[c1++] = a; s1 *= (uint64_t)(2 * a + 1); }
        else          { pr2[c2] = A351695_P[i]; ex2[c2++] = a; s2 *= (uint64_t)(2 * a + 1); }
    }
    L1 = (uint64_t *)malloc((size_t)s1 * sizeof(uint64_t));
    L2 = (uint64_t *)malloc((size_t)s2 * sizeof(uint64_t));
    La = (uint64_t *)malloc((size_t)s2 * sizeof(uint64_t));
    Lb = (uint64_t *)malloc((size_t)s2 * sizeof(uint64_t));
    n1 = A351695_gen(L1, pr1, ex1, c1, lim);
    n2 = A351695_gen(L2, pr2, ex2, c2, lim);
    if (r == 0) {
        for (q = 0; q < n2; q++) La[na++] = L2[q];
    } else {
        for (q = 0; q < n2; q++) {
            if (L2[q] % 3 == 1) La[na++] = L2[q]; else Lb[nb++] = L2[q];
        }
    }
    qsort(La, na, sizeof(uint64_t), A351695_cmp);
    if (nb) qsort(Lb, nb, sizeof(uint64_t), A351695_cmp);
    for (q = 0; q < n1; q++) {
        uint64_t d1 = L1[q];
        const uint64_t *arr;
        size_t len, lo, hi;
        if (r == 0) { arr = La; len = na; }
        else {
            uint64_t need = (r * (d1 % 3)) % 3;
            if (need == 1) { arr = La; len = na; } else { arr = Lb; len = nb; }
        }
        lo = A351695_lower(arr, len, d1, t, 0);
        hi = A351695_lower(arr, len, d1, t, 1);
        if (hi > lo) count += (uint64_t)(hi - lo);
    }
    free(L1); free(L2); free(La); free(Lb);
    return count;
}

static void A351695_round(uint64_t B)
{
    size_t k;
    uint64_t R = A351695_R0;
    int i;
    A351695_B = B;
    A351695_nc = 0;
    for (i = 0; i < 15; i++) A351695_e[i] = 0;
    A351695_dfs(1, 0);
    qsort(A351695_cand, A351695_nc, sizeof(uint64_t), A351695_cmp);
    for (k = 0; k < A351695_nc; k++) {
        uint64_t m = A351695_cand[k], x = m, v;
        int e[15];
        for (i = 0; i < 15; i++) {
            e[i] = 0;
            while (x % A351695_P[i] == 0) { x /= A351695_P[i]; e[i]++; }
        }
        if (A351695_ub(e) <= R) continue;
        v = A351695_exact(m);
        if (v > R) {
            R = v;
            if (A351695_nrec == A351695_reccap) {
                A351695_reccap = A351695_reccap ? A351695_reccap * 2 : 64;
                A351695_rec = (uint64_t *)realloc(A351695_rec, A351695_reccap * sizeof(uint64_t));
            }
            A351695_rec[A351695_nrec++] = v;
        }
    }
    A351695_R0 = R;
    A351695_Bprev = B;
}

seq_t a(idx_t n)
{
    while (A351695_nrec < (size_t)n) {
        uint64_t B = A351695_Bprev ? A351695_Bprev * 4 : 4096;
        A351695_round(B);
    }
    return (seq_t)A351695_rec[(size_t)n - 1];
}
