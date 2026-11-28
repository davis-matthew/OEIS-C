/*
 * A153446  Terms in A046034 which are pairwise products of terms in A046034.
 * https://oeis.org/A153446
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   search, not a closed form. For each digit length k, enumerate
 *            pairs d <= e of numbers with all prime digits (A046034) and keep
 *            the products d*e with k digits that also have all prime digits.
 *            e is built from its last digit upward, and a branch is cut as
 *            soon as a low digit of d*e is not prime, bec...
 * Range:     u8 n <= 4, u16 n <= 39, u32 n <= 1157, u64 n <= 10410,
 *            u128 n <= 10410, big any n
 * Validated: full, pass, 10410 terms through n = 10410 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static const unsigned char A153446_isp[10] = {0,0,1,1,0,1,0,1,0,0};

static uint64_t A153446_pd(uint64_t n)
{
    static const uint64_t prime_map[5] = {0, 2, 3, 5, 7};
    uint64_t mapped[64];
    int cnt = 0;
    uint64_t temp = n;
    while (temp > 0) {
        temp -= 1;
        mapped[cnt++] = prime_map[(unsigned)(temp % 4) + 1];
        temp /= 4;
    }
    uint64_t result = 0;
    for (int i = cnt - 1; i >= 0; --i) result = result * 10 + mapped[i];
    return result;
}

static bool A153446_allp(uint64_t x)
{
    if (x == 0) return false;
    while (x) {
        if (!A153446_isp[x % 10]) return false;
        x /= 10;
    }
    return true;
}

static uint64_t *A153446_buf = 0;
static size_t A153446_bcnt = 0, A153446_bcap = 0;

static void A153446_push(uint64_t v)
{
    if (A153446_bcnt == A153446_bcap) {
        size_t nc = A153446_bcap ? A153446_bcap * 2 : 1024;
        A153446_buf = (uint64_t *)realloc(A153446_buf, nc * sizeof(uint64_t));
        A153446_bcap = nc;
    }
    A153446_buf[A153446_bcnt++] = v;
}

static void A153446_dfs(uint64_t d, uint64_t e, uint64_t p,
                        uint64_t lo, uint64_t hi)
{
    static const uint64_t digs[4] = {2, 3, 5, 7};
    uint64_t P = d * e; /* < hi guaranteed by caller */
    if (!A153446_isp[(P / (p / 10)) % 10]) return;
    if (e >= d && P >= lo && A153446_allp(P)) A153446_push(P);
    uint64_t lim = (hi - 1) / d;
    for (int i = 0; i < 4; i++) {
        uint64_t e2 = digs[i] * p + e;
        if (e2 > lim) break;
        A153446_dfs(d, e2, p * 10, lo, hi);
    }
}

static int A153446_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static uint64_t *A153446_res = 0;
static size_t A153446_rcnt = 0, A153446_rcap = 0;
static int A153446_k = 1;

static void A153446_gen(int k)
{
    uint64_t lo = 1;
    for (int i = 1; i < k; i++) lo *= 10;
    uint64_t hi = lo * 10;
    A153446_bcnt = 0;
    for (uint64_t m = 1;; m++) {
        uint64_t d = A153446_pd(m);
        if (d > (hi - 1) / d) break;
        if (d % 10 == 2) continue;
        static const uint64_t last[3] = {3, 5, 7};
        for (int i = 0; i < 3; i++) {
            if (last[i] > (hi - 1) / d) break;
            A153446_dfs(d, last[i], 10, lo, hi);
        }
    }
    if (A153446_bcnt > 1)
        qsort(A153446_buf, A153446_bcnt, sizeof(uint64_t), A153446_cmp);
    for (size_t i = 0; i < A153446_bcnt; i++) {
        if (i > 0 && A153446_buf[i] == A153446_buf[i - 1]) continue;
        if (A153446_rcnt == A153446_rcap) {
            size_t nc = A153446_rcap ? A153446_rcap * 2 : 1024;
            A153446_res = (uint64_t *)realloc(A153446_res, nc * sizeof(uint64_t));
            A153446_rcap = nc;
        }
        A153446_res[A153446_rcnt++] = A153446_buf[i];
    }
}

seq_t a(idx_t n)
{
    while (A153446_rcnt < (size_t)n && A153446_k < 18) {
        A153446_k++;
        A153446_gen(A153446_k);
    }
    if ((size_t)n > A153446_rcnt || n == 0) return 0;
    uint64_t v = A153446_res[n - 1];
    seq_t r = 0;
    uint64_t pw = 1;
    while (pw <= v / 10) pw *= 10;
    while (pw) {
        r = r * 10 + (unsigned)((v / pw) % 10);
        pw /= 10;
    }
    return r;
}
