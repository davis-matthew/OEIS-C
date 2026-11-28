/*
 * A343137  Positions of records in A188172.
 * https://oeis.org/A343137
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. a(n) is the n-th distinct value of
 *            min{ m : A188172(m) >= c } over c = 0, 1, 2, ... The search only
 *            needs odd m whose primes in each residue class mod 8 are the
 *            smallest ones, with non-increasing exponents. The bound doubles
 *            until the n-th record is found
 * Range:     u8 n <= 3, u16 n <= 11, u32 n <= 32, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define A343137_NP 450
#define A343137_MAXC 2048

static int A343137_pr[A343137_NP * 8];
static int A343137_np = 0;
static int A343137_cp[4][A343137_NP * 8];
static int A343137_cn[4];
static seq_t A343137_L;
static seq_t A343137_best[A343137_MAXC];
static unsigned char A343137_has[A343137_MAXC];
static seq_t A343137_m[A343137_MAXC];
static unsigned char A343137_mh[A343137_MAXC];

static void A343137_init(void)
{
    if (A343137_np) return;
    static unsigned char comp[4000];
    int cnt = 0;
    for (int i = 2; i < 4000; i++) {
        if (comp[i]) continue;
        for (int j = i * i; j < 4000; j += i) comp[j] = 1;
        if (i == 2) continue;
        A343137_pr[cnt++] = i;
        int c = (i & 7) >> 1;
        A343137_cp[c][A343137_cn[c]++] = i;
    }
    A343137_np = cnt;
}

static void A343137_dfs(seq_t v, int lastp, int *ni, int *cap, const unsigned long long *d)
{
    unsigned long long cnt = d[7];
    if (cnt < A343137_MAXC) {
        if (!A343137_has[cnt] || v < A343137_best[cnt]) {
            A343137_has[cnt] = 1;
            A343137_best[cnt] = v;
        }
    }
    for (int c = 0; c < 4; c++) {
        if (ni[c] >= A343137_cn[c]) continue;
        int p = A343137_cp[c][ni[c]];
        if (p < lastp) continue;
        if (v > A343137_L / p) continue;
        seq_t w = v;
        unsigned long long nd[8];
        memcpy(nd, d, sizeof(nd));
        int r = 1;
        for (int e = 1; e <= cap[c]; e++) {
            if (w > A343137_L / p) break;
            w = w * p;
            r = (r * p) & 7;
            for (int i = 0; i < 8; i++) nd[(i * r) & 7] += d[i];
            int ni2[4], cap2[4];
            memcpy(ni2, ni, sizeof(ni2));
            memcpy(cap2, cap, sizeof(cap2));
            ni2[c]++;
            cap2[c] = e;
            A343137_dfs(w, p + 1, ni2, cap2, nd);
        }
    }
}

seq_t a(idx_t n)
{
    A343137_init();
    seq_t limit = 4;
    bool last = false;
    for (int iter = 0; iter < 200; iter++) {
        A343137_L = limit;
        memset(A343137_has, 0, sizeof(A343137_has));
        int ni[4] = {0, 0, 0, 0};
        int cap[4] = {200, 200, 200, 200};
        unsigned long long d[8] = {0, 1, 0, 0, 0, 0, 0, 0};
        A343137_dfs((seq_t)1, 0, ni, cap, d);
        /* suffix minima */
        bool any = false;
        for (int c = A343137_MAXC - 1; c >= 0; c--) {
            A343137_mh[c] = 0;
            if (any) { A343137_m[c] = A343137_m[c + 1]; A343137_mh[c] = 1; }
            if (A343137_has[c] && (!A343137_mh[c] || A343137_best[c] < A343137_m[c])) {
                A343137_m[c] = A343137_best[c];
                A343137_mh[c] = 1;
            }
            if (A343137_mh[c]) any = true;
        }
        idx_t k = 0;
        bool first = true;
        seq_t prev = 0;
        for (int c = 0; c < A343137_MAXC; c++) {
            if (!A343137_mh[c]) continue;
            if (first || A343137_m[c] != prev) {
                k++;
                prev = A343137_m[c];
                first = false;
                if (k == n) return A343137_m[c];
            }
        }
        if (last) break;
        seq_t nl = limit * 4;
        if (nl / 4 != limit) {
            limit = (seq_t)0 - 1;   /* fixed-width overflow: final pass at max */
            last = true;
        } else {
            limit = nl;
        }
    }
    return 0;
}
