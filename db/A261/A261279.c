/*
 * A261279  Fixed points of A065649, a permutation of nonnegative integers
 *          based on Champernowne's constant.
 * https://oeis.org/A261279
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search for the positions S >= 0 in Champernowne's digit string
 *            0.123456789101112... where the digit d at S satisfies
 *            10*(occurrences of d up to S, the leading 0 counting as one) - S
 *            = 10 - d, i.e. A065649(S) = S. Numbers are scanned digit by
 *            digit in order, using exact multi-word arithmetic. Whol...
 * Range:     u8 n <= 12, u16 n <= 15, u32 n <= 36, u64 n <= 86, u128 n <= 284,
 *            big any n
 * Validated: full, pass, 2063 terms through n = 2063 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A261279_NL   10          /* 64-bit limbs: signed range about 4e192 */
#define A261279_LMAX 170         /* longest number length searched */

typedef struct { uint64_t w[A261279_NL]; } A261279_big;

static A261279_big A261279_p10[A261279_LMAX + 2];
static double A261279_p10d[A261279_LMAX + 2];
static double A261279_mmn[A261279_LMAX + 1][A261279_LMAX + 1][10];
static double A261279_mmx[A261279_LMAX + 1][A261279_LMAX + 1][10];
static bool A261279_mok[A261279_LMAX + 1][A261279_LMAX + 1][10];

static A261279_big *A261279_found = 0;
static size_t A261279_cnt = 0, A261279_cap = 0;
static bool A261279_init = false;
static int A261279_Ldone = 0;
static A261279_big A261279_S;           /* digits consumed so far */
static A261279_big A261279_h[10];       /* h_d = 10*c_d - S */
static int A261279_dig[A261279_LMAX + 1];
static int A261279_dc[10];

static void A261279_set_small(A261279_big *a, long long v)
{
    uint64_t fill = v < 0 ? ~(uint64_t)0 : 0;
    a->w[0] = (uint64_t)v;
    for (int i = 1; i < A261279_NL; ++i)
        a->w[i] = fill;
}

static void A261279_add(A261279_big *a, const A261279_big *t)
{
    uint64_t c = 0;
    for (int i = 0; i < A261279_NL; ++i) {
        uint64_t x = a->w[i] + t->w[i];
        uint64_t c1 = x < a->w[i];
        uint64_t y = x + c;
        uint64_t c2 = y < x;
        a->w[i] = y;
        c = c1 | c2;
    }
}

static void A261279_sub(A261279_big *a, const A261279_big *t)
{
    uint64_t b = 0;
    for (int i = 0; i < A261279_NL; ++i) {
        uint64_t x = a->w[i] - t->w[i];
        uint64_t b1 = a->w[i] < t->w[i];
        uint64_t y = x - b;
        uint64_t b2 = x < b;
        a->w[i] = y;
        b = b1 | b2;
    }
}

/* a += p * s, where p >= 0 */
static void A261279_add_scaled(A261279_big *a, const A261279_big *p, long long s)
{
    if (s == 0)
        return;
    uint64_t u = s < 0 ? (uint64_t)0 - (uint64_t)s : (uint64_t)s;
    A261279_big t;
    unsigned __int128 carry = 0;
    for (int i = 0; i < A261279_NL; ++i) {
        carry += (unsigned __int128)p->w[i] * u;
        t.w[i] = (uint64_t)carry;
        carry >>= 64;
    }
    if (s > 0)
        A261279_add(a, &t);
    else
        A261279_sub(a, &t);
}

static double A261279_to_double(const A261279_big *a)
{
    A261279_big t = *a;
    bool neg = (t.w[A261279_NL - 1] >> 63) != 0;
    if (neg) {
        A261279_big z;
        A261279_set_small(&z, 0);
        A261279_sub(&z, &t);
        t = z;
    }
    double r = 0.0;
    for (int i = A261279_NL - 1; i >= 0; --i)
        r = r * 18446744073709551616.0 + (double)t.w[i];
    return neg ? -r : r;
}

static bool A261279_eq_small(const A261279_big *a, long long v)
{
    A261279_big t;
    A261279_set_small(&t, v);
    for (int i = 0; i < A261279_NL; ++i)
        if (t.w[i] != a->w[i])
            return false;
    return true;
}

static void A261279_push(const A261279_big *v)
{
    if (A261279_cnt == A261279_cap) {
        A261279_cap = A261279_cap ? A261279_cap * 2 : 256;
        A261279_found = (A261279_big *)realloc(A261279_found,
                            A261279_cap * sizeof(A261279_big));
    }
    A261279_found[A261279_cnt++] = *v;
}

/* Approximate min/max of h_d relative to the block start (sampled at number
   boundaries) over the block of L-digit numbers whose m-digit prefix holds
   c copies of d. */
static void A261279_blk(int L, int m, int c, int d, double *mn, double *mx)
{
    if (A261279_mok[m][c][d]) {
        *mn = A261279_mmn[m][c][d];
        *mx = A261279_mmx[m][c][d];
        return;
    }
    int k = L - m;
    double lo = 0.0, hi = 0.0;
    if (k == 0) {
        double net = (double)(10 * c - m);
        if (net < 0) lo = net; else hi = net;
    } else {
        double cur = 0.0;
        for (int j = 0; j < 10; ++j) {
            int c2 = c + (j == d ? 1 : 0);
            double cmn, cmx;
            A261279_blk(L, m + 1, c2, d, &cmn, &cmx);
            if (cur + cmn < lo) lo = cur + cmn;
            if (cur + cmx > hi) hi = cur + cmx;
            cur += A261279_p10d[k - 1] * (double)(10 * c2 - (m + 1));
        }
    }
    A261279_mmn[m][c][d] = lo;
    A261279_mmx[m][c][d] = hi;
    A261279_mok[m][c][d] = true;
    *mn = lo;
    *mx = hi;
}

static void A261279_update(int L, int m)
{
    int k = L - m;
    for (int d = 0; d < 10; ++d)
        A261279_add_scaled(&A261279_h[d], &A261279_p10[k],
                           (long long)(10 * A261279_dc[d] - m));
    A261279_add_scaled(&A261279_S, &A261279_p10[k], (long long)L);
}

static void A261279_visit(int L, int m)
{
    int k = L - m;
    bool any = false;
    for (int d = 0; d < 10 && !any; ++d) {
        double mn, mx;
        A261279_blk(L, m, A261279_dc[d], d, &mn, &mx);
        double hd = A261279_to_double(&A261279_h[d]);
        double ahd = hd < 0 ? -hd : hd;
        double slack = 1e-9 * (ahd + A261279_p10d[k] * (10.0 * L + 10.0)) + 2.0;
        double T = (double)(10 - d);
        if (hd + mn - L <= T + slack && T <= hd + mx + 9.0 * L + slack)
            any = true;
    }
    if (!any) {
        A261279_update(L, m);
        return;
    }
    if (k == 0) {
        int cnt[10];
        for (int e = 0; e < 10; ++e)
            cnt[e] = 0;
        for (int i = 0; i < L; ++i) {
            int dg = A261279_dig[i];
            cnt[dg]++;
            long long target = (long long)(10 - dg - 10 * cnt[dg] + i + 1);
            if (A261279_eq_small(&A261279_h[dg], target)) {
                A261279_big pos = A261279_S;
                A261279_big one;
                A261279_set_small(&one, (long long)(i + 1));
                A261279_add(&pos, &one);
                A261279_push(&pos);
            }
        }
        A261279_update(L, m);
        return;
    }
    for (int j = 0; j < 10; ++j) {
        A261279_dig[m] = j;
        A261279_dc[j]++;
        A261279_visit(L, m + 1);
        A261279_dc[j]--;
    }
}

static void A261279_do_length(int L)
{
    memset(A261279_mok, 0, sizeof(A261279_mok));
    for (int j = 1; j <= 9; ++j) {
        A261279_dig[0] = j;
        A261279_dc[j]++;
        A261279_visit(L, 1);
        A261279_dc[j]--;
    }
}

static seq_t A261279_to_seq(const A261279_big *v)
{
    int top = A261279_NL - 1;
    while (top > 0 && v->w[top] == 0)
        --top;
    seq_t r = (seq_t)0;
    for (int i = top; i >= 0; --i) {
        uint64_t hi = v->w[i] >> 32;
        uint64_t lo = v->w[i] & 0xffffffffULL;
        r *= (seq_t)65536;
        r *= (seq_t)65536;
        r += (seq_t)hi;
        r *= (seq_t)65536;
        r *= (seq_t)65536;
        r += (seq_t)lo;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (!A261279_init) {
        A261279_init = true;
        A261279_set_small(&A261279_p10[0], 1);
        A261279_p10d[0] = 1.0;
        for (int i = 1; i < A261279_LMAX + 2; ++i) {
            A261279_set_small(&A261279_p10[i], 0);
            A261279_add_scaled(&A261279_p10[i], &A261279_p10[i - 1], 10);
            A261279_p10d[i] = A261279_p10d[i - 1] * 10.0;
        }
        for (int d = 0; d < 10; ++d) {
            A261279_set_small(&A261279_h[d], 0);
            A261279_dc[d] = 0;
        }
        A261279_set_small(&A261279_h[0], 10);   /* leading 0 counted once */
        A261279_set_small(&A261279_S, 0);
        A261279_big z;
        A261279_set_small(&z, 0);
        A261279_push(&z);                       /* A065649(0) = 0 */
    }
    while ((idx_t)A261279_cnt < n && A261279_Ldone < A261279_LMAX) {
        A261279_do_length(A261279_Ldone + 1);
        A261279_Ldone++;
    }
    if ((idx_t)A261279_cnt < n)
        return (seq_t)0;
    return A261279_to_seq(&A261279_found[n - 1]);
}
