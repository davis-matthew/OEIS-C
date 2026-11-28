/*
 * A355771  a(n) is the smallest integer that has exactly n divisors from
 *          A333369.
 * https://oeis.org/A355771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least m such that exactly n divisors of m are in A333369
 *            (digit-parity numbers); computed by a segmented divisor-count
 *            sieve over generated A333369 numbers
 * Range:     u8 n <= 7, u16 n <= 23, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: full, pass, 87 terms through n = 87 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

typedef unsigned long long A355771_u64;

static A355771_u64 *A355771_good = NULL;
static A355771_u64 *A355771_nxt = NULL;
static size_t A355771_ng = 0, A355771_gcap = 0;
static A355771_u64 A355771_limit = 0;
static A355771_u64 A355771_done = 0;
static A355771_u64 A355771_first[4096];
static int A355771_cnt[10];

static void A355771_push(A355771_u64 v)
{
    if (A355771_ng >= A355771_gcap) {
        A355771_gcap = A355771_gcap ? A355771_gcap * 2 : 1024;
        A355771_good = (A355771_u64 *)realloc(A355771_good, A355771_gcap * sizeof(A355771_u64));
    }
    A355771_good[A355771_ng++] = v;
}

static int A355771_need(void)
{
    int need = 0;
    for (int d = 0; d < 10; ++d) {
        int c = A355771_cnt[d];
        if (c == 0) continue;
        if (d & 1) { if (!(c & 1)) need++; }
        else { if (c & 1) need++; }
    }
    return need;
}

static void A355771_dfs(int len, int pos, A355771_u64 v)
{
    int rem = len - pos;
    if (A355771_need() > rem) return;
    if (rem == 0) {
        if (v <= A355771_limit) A355771_push(v);
        return;
    }
    for (int d = (pos == 0 ? 1 : 0); d < 10; ++d) {
        A355771_cnt[d]++;
        A355771_dfs(len, pos + 1, v * 10 + (A355771_u64)d);
        A355771_cnt[d]--;
    }
}

static int A355771_cmp(const void *a, const void *b)
{
    A355771_u64 x = *(const A355771_u64 *)a, y = *(const A355771_u64 *)b;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static void A355771_regen(A355771_u64 newlimit, A355771_u64 lo)
{
    A355771_limit = newlimit;
    A355771_ng = 0;
    int digits = 0;
    for (A355771_u64 t = newlimit; t; t /= 10) digits++;
    memset(A355771_cnt, 0, sizeof(A355771_cnt));
    for (int len = 1; len <= digits; ++len) A355771_dfs(len, 0, 0);
    qsort(A355771_good, A355771_ng, sizeof(A355771_u64), A355771_cmp);
    A355771_nxt = (A355771_u64 *)realloc(A355771_nxt, (A355771_gcap + 1) * sizeof(A355771_u64));
    for (size_t i = 0; i < A355771_ng; ++i) {
        A355771_u64 d = A355771_good[i];
        A355771_nxt[i] = ((lo + d - 1) / d) * d;
    }
}

#define A355771_B (1u << 20)

seq_t a(idx_t n)
{
    static unsigned short *blk = NULL;
    if (n == 0 || n >= 4096) return 0;
    if (!blk) blk = (unsigned short *)malloc(A355771_B * sizeof(unsigned short));

    while (A355771_first[n] == 0) {
        A355771_u64 lo = A355771_done + 1;
        A355771_u64 hi = lo + A355771_B;
        if (hi > A355771_limit) {
            A355771_u64 nl = hi * 4;
            if (nl < 1000000ULL) nl = 1000000ULL;
            A355771_regen(nl, lo);
        }
        memset(blk, 0, A355771_B * sizeof(unsigned short));
        for (size_t i = 0; i < A355771_ng; ++i) {
            A355771_u64 d = A355771_good[i];
            if (d >= hi) break;
            A355771_u64 m = A355771_nxt[i];
            while (m < hi) { blk[m - lo]++; m += d; }
            A355771_nxt[i] = m;
        }
        for (A355771_u64 j = 0; j < A355771_B; ++j) {
            unsigned c = blk[j];
            if (c > 0 && c < 4096 && A355771_first[c] == 0) A355771_first[c] = lo + j;
        }
        A355771_done = hi - 1;
    }
    return (seq_t)A355771_first[n];
}
