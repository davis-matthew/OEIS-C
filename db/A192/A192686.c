/*
 * A192686  Record values in A048377.
 * https://oeis.org/A192686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048377(A067043(n)); records of A048377 found by
 *            iterating next record = A048377 of the smallest m > current with
 *            larger A048377 (digit-wise greedy search)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define R_MAXD 80
#define R_MAXL (R_MAXD * 10 + 16)

/* Build the digit string of A048377 for the decimal digits dg[0..k-1]; returns its length. */
static int r_build(const int *dg, int k, char *out)
{
    int L = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j <= dg[i]; ++j)
            out[L++] = (char)dg[i];
    }
    return L;
}

static int r_greater(const char *a, int la, const char *b, int lb)
{
    if (la != lb)
        return la > lb;
    return memcmp(a, b, (size_t)la) > 0;
}

/* Is (m[0..fixed-1] followed by 9s up to length kk) > target? */
static int r_test(int *m, int fixed, int kk, const char *T, int lt)
{
    static char buf[R_MAXL];
    int tmp[R_MAXD];
    for (int i = 0; i < kk; ++i)
        tmp[i] = (i < fixed) ? m[i] : 9;
    int L = r_build(tmp, kk, buf);
    return r_greater(buf, L, T, lt);
}

static void r_fill(int *m, int start, int kk, const char *T, int lt)
{
    for (int j = start; j < kk; ++j) {
        for (int e = 0; e <= 9; ++e) {
            m[j] = e;
            if (r_test(m, j + 1, kk, T, lt))
                break;
        }
    }
}

/* Advance cd (k digits) to the next record; returns new digit count. */
static int r_next(int *cd, int k)
{
    static char T[R_MAXL];
    int lt = r_build(cd, k, T);
    int m[R_MAXD];
    for (int kk = k; kk < R_MAXD; ++kk) {
        if (kk == k) {
            for (int i = k - 1; i >= 0; --i) {
                for (int d = cd[i] + 1; d <= 9; ++d) {
                    for (int j = 0; j < i; ++j)
                        m[j] = cd[j];
                    m[i] = d;
                    if (r_test(m, i + 1, kk, T, lt)) {
                        r_fill(m, i + 1, kk, T, lt);
                        for (int j = 0; j < kk; ++j)
                            cd[j] = m[j];
                        return kk;
                    }
                }
            }
        } else {
            for (int d = 1; d <= 9; ++d) {
                m[0] = d;
                if (r_test(m, 1, kk, T, lt)) {
                    r_fill(m, 1, kk, T, lt);
                    for (int j = 0; j < kk; ++j)
                        cd[j] = m[j];
                    return kk;
                }
            }
        }
    }
    return k;
}

seq_t a(idx_t n)
{
    static int cd[R_MAXD];
    static int ck = 0;
    static idx_t cidx = 0;

    if (cidx == 0 || n < cidx) {
        cd[0] = 1;
        ck = 1;
        cidx = 1;
    }
    while (cidx < n) {
        ck = r_next(cd, ck);
        ++cidx;
    }

    seq_t res = 0;
    for (int i = 0; i < ck; ++i) {
        for (int j = 0; j <= cd[i]; ++j)
            res = res * 10 + cd[i];
    }
    return res;
}
