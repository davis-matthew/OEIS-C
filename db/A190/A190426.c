/*
 * A190426  First differences of A132271 not in A132271.
 * https://oeis.org/A190426
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search, not a closed form. Every first difference
 *            A132271(k)-A132271(k-1) with 10 not dividing k equals
 *            A132271(floor(k/10)), so only the differences d(j) =
 *            A132271(10j) - A132271(10j-1) = (10j+1)*A132271(j) -
 *            10j*A132271(j-1) can lie outside A132271. a(n) is the n-th
 *            smallest distinct d(j) that...
 * Range:     u8 n <= 8, u16 n <= 154, u32 n <= 4046, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

static uint64_t A132271_a(uint64_t n)
{
    uint64_t prod = 1;
    uint64_t t = n;
    while (t) {
        prod *= (t + 1);
        t /= 10;
    }
    return prod;
}

/* A132271 is strictly increasing, so binary search decides membership */
static int A190426_in_A132271(uint64_t v)
{
    uint64_t lo = 0, hi = 1;
    while (A132271_a(hi) < v) { lo = hi; hi *= 2; }
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A132271_a(mid) < v) lo = mid + 1;
        else hi = mid;
    }
    return A132271_a(lo) == v;
}

static uint64_t A190426_d(uint64_t j)
{
    return (10 * j + 1) * A132271_a(j) - 10 * j * A132271_a(j - 1);
}

static int A190426_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

/* sorted distinct d(j), j = 1..J, not in A132271; if complete, keep only
   values below A132271(J+1), which every d(j) with j > J exceeds */
static uint64_t *A190426_build(uint64_t J, int complete, size_t *cnt_out)
{
    uint64_t *buf = (uint64_t *)malloc((size_t)J * sizeof(uint64_t));
    size_t cnt = 0;
    uint64_t limit = A132271_a(J + 1);
    for (uint64_t j = 1; j <= J; j++) {
        uint64_t d = A190426_d(j);
        if (complete && d >= limit) continue;
        if (!A190426_in_A132271(d)) buf[cnt++] = d;
    }
    qsort(buf, cnt, sizeof(uint64_t), A190426_cmp);
    size_t u = 0;
    for (size_t i = 0; i < cnt; i++) {
        if (u == 0 || buf[u - 1] != buf[i]) buf[u++] = buf[i];
    }
    *cnt_out = u;
    return buf;
}

static uint64_t *A190426_trunc = NULL;
static size_t A190426_trunc_cnt = 0;
static uint64_t *A190426_full = NULL;
static size_t A190426_full_cnt = 0;

seq_t a(idx_t n)
{
    if (!A190426_trunc)
        A190426_trunc = A190426_build(5050, 0, &A190426_trunc_cnt);
    if (n >= 1 && (size_t)n <= A190426_trunc_cnt)
        return (seq_t)A190426_trunc[n - 1];

    uint64_t J = 8192;
    while ((size_t)n > A190426_full_cnt) {
        if (A190426_full) free(A190426_full);
        A190426_full = A190426_build(J, 1, &A190426_full_cnt);
        J *= 2;
    }
    return (seq_t)A190426_full[n - 1];
}
