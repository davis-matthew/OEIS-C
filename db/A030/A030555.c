/*
 * A030555  a(n)=least k such that base 6 representation of n begins at s(k),
 *          where s=A030548.
 * https://oeis.org/A030555
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-6 digits of n occur in the
 *            base-6 Champernowne word A030548 starting at position k;
 *            computed by constructing candidate numbers m (d digits) for each
 *            digit-length d and offset j, then verifying
 * Range:     u8 n <= 38, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A030555_pow6(int k)
{
    seq_t r = 1;
    for (int i = 0; i < k; ++i) r = r * 6;
    return r;
}

static seq_t A030555_val(const int *w, int a, int b)
{
    seq_t r = 0;
    for (int i = a; i < b; ++i) r = r * 6 + (seq_t)w[i];
    return r;
}

/* check that concatenation m, m+1, ... has w starting at digit offset j of m */
static bool A030555_verify(seq_t m, int j, const int *w, int L)
{
    int i = 0;
    int k = j;
    seq_t cur = m;
    while (i < L) {
        int dg[200];
        int len = 0;
        seq_t x = cur;
        while (x > 0) {
            dg[len++] = (int)(long long)(x % 6);
            x = x / 6;
        }
        /* dg is least significant first */
        while (k < len && i < L) {
            if (dg[len - 1 - k] != w[i]) return false;
            ++k;
            ++i;
        }
        ++cur;
        k = 0;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    int w[80];
    int L = 0;
    {
        int tmp[80];
        idx_t x = n;
        while (x > 0) {
            tmp[L++] = (int)(x % 6);
            x /= 6;
        }
        for (int i = 0; i < L; ++i) w[i] = tmp[L - 1 - i];
    }

    seq_t start = 1;           /* position of first d-digit number */
    seq_t lo = 1;              /* 6^(d-1) */
    for (int d = 1; d <= L; ++d) {
        seq_t hi = lo * 6;
        if (hi / 6 != lo) break;   /* overflow: answer cannot fit */
        bool found = false;
        seq_t best = 0;
        for (int j = 0; j < d; ++j) {
            seq_t cand[8];
            int nc = 0;
            int s = d - j;
            if (s >= L) {
                if (j == 0) cand[nc++] = A030555_val(w, 0, L) * A030555_pow6(d - L);
                else cand[nc++] = lo + A030555_val(w, 0, L) * A030555_pow6(d - j - L);
            } else {
                seq_t S = A030555_val(w, 0, s);
                int t = L - s;
                if (s == d) {
                    cand[nc++] = S;
                } else {
                    int p = d - s;
                    seq_t ps = A030555_pow6(s);
                    if (t >= d) {
                        seq_t v = A030555_val(w, s, s + d);
                        if (v > 0) cand[nc++] = v - 1;
                    }
                    seq_t Q;
                    if (t <= p) Q = A030555_val(w, s, L) * A030555_pow6(p - t);
                    else Q = A030555_val(w, s, s + p);
                    /* no carry */
                    cand[nc++] = Q * ps + S;
                    /* carry: S all 5s */
                    if (Q >= 1) cand[nc++] = (Q - 1) * ps + (ps - 1);
                    if (t <= p) cand[nc++] = Q * ps + (ps - 1);
                    cand[nc++] = hi - 1;
                }
            }
            for (int c = 0; c < nc; ++c) {
                seq_t m = cand[c];
                if (m < lo || m >= hi) continue;
                if (!A030555_verify(m, j, w, L)) continue;
                seq_t pos = start + (m - lo) * (seq_t)d + (seq_t)j;
                if (!found || pos < best) {
                    best = pos;
                    found = true;
                }
            }
        }
        if (found) return best;
        /* advance to next block */
        start = start + (hi - lo) * 5 / 6 * 0 + (seq_t)5 * lo * (seq_t)d;
        lo = hi;
    }
    return 0;
}
