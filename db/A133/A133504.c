/*
 * A133504  Numbers that set records in A133500.
 * https://oeis.org/A133504
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict record value of A133500 (powertrain map),
 *            found by searching digit strings in increasing order of m with
 *            branch-and-bound pruning
 * Range:     u8 n <= 14, u16 n <= 20, u32 n <= 41, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: full, pass, 81 terms through n = 81 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A133504_u128;

static const A133504_u128 A133504_MAXV = ~(A133504_u128)0;

static A133504_u128 A133504_smul(A133504_u128 a, A133504_u128 b)
{
    if (a == 0 || b == 0) return 0;
    if (b > A133504_MAXV / a) return A133504_MAXV;
    return a * b;
}

static A133504_u128 A133504_spow(A133504_u128 b, int e)
{
    A133504_u128 r = 1;
    for (int i = 0; i < e; i++) r = A133504_smul(r, b);
    return r;
}

static A133504_u128 A133504_maxrest(int r)
{
    if (r <= 0) return 1;
    A133504_u128 v = A133504_spow(387420489u, r / 2);
    if (r & 1) v = A133504_smul(v, 9);
    return v;
}

static A133504_u128 A133504_M;
static int A133504_lod[24];
static uint64_t A133504_found;

static bool A133504_dfs(int i, int d, A133504_u128 P, int base, bool tight, uint64_t cur)
{
    for (int c = (tight ? A133504_lod[i] : 0); c <= 9; c++) {
        bool nt = tight && (c == A133504_lod[i]);
        uint64_t ncur = cur * 10 + (uint64_t)c;
        if ((i & 1) == 0) {
            if (i == d - 1) {
                if (A133504_smul(P, (A133504_u128)c) > A133504_M) {
                    A133504_found = ncur;
                    return true;
                }
            } else {
                A133504_u128 cp = (c == 0) ? 1 : A133504_spow((A133504_u128)c, 9);
                A133504_u128 bound = A133504_smul(P, A133504_smul(cp, A133504_maxrest(d - i - 2)));
                if (bound > A133504_M && A133504_dfs(i + 1, d, P, c, nt, ncur)) return true;
            }
        } else {
            A133504_u128 np = A133504_smul(P, A133504_spow((A133504_u128)base, c));
            if (i == d - 1) {
                if (np > A133504_M) {
                    A133504_found = ncur;
                    return true;
                }
            } else {
                A133504_u128 bound = A133504_smul(np, A133504_maxrest(d - i - 1));
                if (bound > A133504_M && A133504_dfs(i + 1, d, np, 0, nt, ncur)) return true;
            }
        }
    }
    return false;
}

static const int A133504_CAP = 400;
static A133504_u128 A133504_rec[400];
static uint64_t A133504_recn[400];
static int A133504_cnt = 0;

static bool A133504_next(void)
{
    uint64_t lo = A133504_recn[A133504_cnt - 1] + 1;
    A133504_M = A133504_rec[A133504_cnt - 1];
    for (int d = 1; d <= 19; d++) {
        uint64_t p = 1;
        for (int j = 1; j < d; j++) p *= 10;
        uint64_t L = lo > p ? lo : p;
        /* L must have exactly d digits */
        uint64_t t = L;
        int nd = 0;
        while (t > 0) { nd++; t /= 10; }
        if (nd != d) continue;
        t = L;
        for (int j = d - 1; j >= 0; j--) { A133504_lod[j] = (int)(t % 10); t /= 10; }
        if (A133504_dfs(0, d, 1, 0, true, 0)) {
            A133504_rec[A133504_cnt] = 0;
            /* recompute value of found n */
            uint64_t n = A133504_found;
            int dg[24], k = 0;
            while (n > 0) { dg[k++] = (int)(n % 10); n /= 10; }
            A133504_u128 v = 1;
            for (int j = 0; j + 1 < k; j += 2)
                v = A133504_smul(v, A133504_spow((A133504_u128)dg[k - 1 - j], dg[k - 2 - j]));
            if (k & 1) v = A133504_smul(v, (A133504_u128)dg[0]);
            A133504_rec[A133504_cnt] = v;
            A133504_recn[A133504_cnt] = A133504_found;
            A133504_cnt++;
            return true;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    if (A133504_cnt == 0) {
        A133504_rec[0] = 0;
        A133504_recn[0] = 0;
        A133504_cnt = 1;
    }
    while ((idx_t)A133504_cnt < n && A133504_cnt < A133504_CAP) {
        if (!A133504_next()) break;
    }
    if (n < 1 || (idx_t)A133504_cnt < n) return 0;
    A133504_u128 v = A133504_rec[n - 1];
    uint64_t hi = (uint64_t)(v >> 64);
    uint64_t lo = (uint64_t)v;
    if (hi == 0) return (seq_t)lo;
    seq_t r = (seq_t)hi;
    r = r * (seq_t)4294967296ULL;
    r = r * (seq_t)4294967296ULL;
    r = r + (seq_t)lo;
    return r;
}
