/*
 * A278440  Numbers n such that A244112(n) | n.
 * https://oeis.org/A278440
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   search, not a closed form. For each digit length L, every digit
 *            multiset gives r = A244112 of its numbers (count,digit pairs
 *            from 9 down to 0). Arrangements of the multiset are built with a
 *            pruned depth-first search that keeps a prefix only if some
 *            multiple of r is still reachable. Each length's...
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 188, u64 n <= 200, u128 n <= 200,
 *            big any n
 * Validated: full, pass, 200 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A278440_P10[20];
static uint64_t A278440_r;
static int A278440_L;

static uint64_t *A278440_T = 0;
static size_t A278440_Tn = 0, A278440_Tcap = 0;
static int A278440_doneLen = 0;

static void A278440_push(uint64_t v)
{
    if (A278440_Tn == A278440_Tcap) {
        size_t nc = A278440_Tcap ? 2 * A278440_Tcap : 256;
        A278440_T = (uint64_t *)realloc(A278440_T, nc * sizeof(uint64_t));
        A278440_Tcap = nc;
    }
    A278440_T[A278440_Tn++] = v;
}

static int A278440_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A278440_dfs(int rem, uint64_t prefix, int *cnt)
{
    uint64_t base = prefix * A278440_P10[rem];
    uint64_t mn = 0, mx = 0;
    int d, c;
    for (d = 0; d <= 9; d++)
        for (c = 0; c < cnt[d]; c++) mn = mn * 10 + (uint64_t)d;
    for (d = 9; d >= 0; d--)
        for (c = 0; c < cnt[d]; c++) mx = mx * 10 + (uint64_t)d;
    uint64_t lo = base + mn, hi = base + mx;
    uint64_t r = A278440_r;
    uint64_t rmd = lo % r;
    if (rmd != 0 && r - rmd > hi - lo) return;
    if (rem == 0) {
        A278440_push(prefix);
        return;
    }
    for (d = (rem == A278440_L) ? 1 : 0; d <= 9; d++) {
        if (cnt[d] == 0) continue;
        cnt[d]--;
        A278440_dfs(rem - 1, prefix * 10 + (uint64_t)d, cnt);
        cnt[d]++;
    }
}

static void A278440_ms(int d, int left, int *cnt, int rdig)
{
    if (rdig > A278440_L) return;
    if (d == 10) {
        if (left != 0) return;
        int nz = 0, e;
        for (e = 1; e <= 9; e++) if (cnt[e]) { nz = 1; break; }
        if (!nz) return;
        uint64_t r = 0;
        for (e = 9; e >= 0; e--) {
            int c = cnt[e];
            if (c == 0) continue;
            if (c >= 10) r = r * 10 + (uint64_t)(c / 10);
            r = r * 10 + (uint64_t)(c % 10);
            r = r * 10 + (uint64_t)e;
        }
        if (r == 0 || r >= A278440_P10[A278440_L]) return;
        A278440_r = r;
        A278440_dfs(A278440_L, 0, cnt);
        return;
    }
    int c;
    for (c = 0; c <= left; c++) {
        int add = (c == 0) ? 0 : ((c >= 10) ? 3 : 2);
        if (rdig + add > A278440_L) break;
        cnt[d] = c;
        A278440_ms(d + 1, left - c, cnt, rdig + add);
    }
    cnt[d] = 0;
}

static void A278440_process(int L)
{
    int cnt[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    size_t start = A278440_Tn;
    A278440_L = L;
    A278440_ms(0, L, cnt, 0);
    if (A278440_Tn > start)
        qsort(A278440_T + start, A278440_Tn - start, sizeof(uint64_t), A278440_cmp);
}

seq_t a(idx_t n)
{
    if (A278440_P10[0] == 0) {
        int i;
        A278440_P10[0] = 1;
        for (i = 1; i < 20; i++) A278440_P10[i] = A278440_P10[i - 1] * 10;
    }
    if (n < 1) return 0;
    while ((idx_t)A278440_Tn < n && A278440_doneLen < 19) {
        A278440_doneLen++;
        A278440_process(A278440_doneLen);
    }
    if ((idx_t)A278440_Tn < n) return 0;
    return (seq_t)A278440_T[n - 1];
}
