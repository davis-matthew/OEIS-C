/*
 * A069775  Permutation of natural numbers induced by the automorphism
 *          gma069775! acting on the parenthesizations encoded by A014486.
 * https://oeis.org/A069775
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014486-rank of f(T_n), where T_n is the n-th tree of
 *            A014486 (word "(A)B" = cons(A,B)), with f(nil) = nil,
 *            f(cons(nil,b)) = cons(nil,b), f(cons(cons(x,y),z)) =
 *            cons(f(cons(x,z)), y)
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

#define G69775_MAXR 64

static unsigned long long g69775_W[G69775_MAXR][G69775_MAXR + 1];
static int g69775_init = 0;

static void g69775_setup(void)
{
    int r, h;
    if (g69775_init) return;
    for (r = 0; r < G69775_MAXR; r++)
        for (h = 0; h <= G69775_MAXR; h++)
            g69775_W[r][h] = 0;
    g69775_W[0][0] = 1;
    for (r = 1; r < G69775_MAXR; r++) {
        for (h = 0; h < G69775_MAXR; h++) {
            unsigned long long v = g69775_W[r - 1][h + 1];
            if (h > 0) v += g69775_W[r - 1][h - 1];
            g69775_W[r][h] = v;
        }
    }
    g69775_init = 1;
}

/* index of the ')' matching the '(' at position 0 */
static int g69775_first_end(const char *in, int len)
{
    int d = 0, i;
    for (i = 0; i < len; i++) {
        if (in[i] == '(') d++;
        else {
            d--;
            if (d == 0) return i;
        }
    }
    return len - 1;
}

static void g69775_rec(const char *in, int len, char *out)
{
    int e, alen, blen, e2, xlen, ylen, tlen;
    char tmp[2 * G69775_MAXR + 4];
    if (len == 0) return;
    e = g69775_first_end(in, len);
    alen = e - 1;
    blen = len - e - 1;
    if (alen == 0) {
        memcpy(out, in, (size_t)len);
        return;
    }
    /* A = in[1..e) = "(" X ")" Y */
    e2 = g69775_first_end(in + 1, alen);
    xlen = e2 - 1;
    ylen = alen - e2 - 1;
    /* tmp = "(" X ")" B */
    tmp[0] = '(';
    memcpy(tmp + 1, in + 2, (size_t)xlen);
    tmp[1 + xlen] = ')';
    memcpy(tmp + 2 + xlen, in + e + 1, (size_t)blen);
    tlen = xlen + 2 + blen;
    out[0] = '(';
    g69775_rec(tmp, tlen, out + 1);
    out[1 + tlen] = ')';
    memcpy(out + 2 + tlen, in + 2 + e2, (size_t)ylen);
}

seq_t a(idx_t n)
{
    unsigned long long idx = (unsigned long long)n;
    unsigned long long offset = 0;
    int m = 0, L, i, h;
    char w[2 * G69775_MAXR + 4], o[2 * G69775_MAXR + 4];
    unsigned long long res;

    g69775_setup();
    for (;;) {
        unsigned long long c = g69775_W[2 * m][0];
        if (idx < c || m >= 31) break;
        idx -= c;
        offset += c;
        m++;
    }
    L = 2 * m;
    h = 0;
    for (i = 0; i < L; i++) {
        int r = L - i - 1;
        unsigned long long cnt = (h > 0) ? g69775_W[r][h - 1] : 0;
        if (idx < cnt) {
            w[i] = ')';
            h--;
        } else {
            idx -= cnt;
            w[i] = '(';
            h++;
        }
    }
    g69775_rec(w, L, o);
    res = 0;
    h = 0;
    for (i = 0; i < L; i++) {
        int r = L - i - 1;
        if (o[i] == '(') {
            if (h > 0) res += g69775_W[r][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)offset + (seq_t)res;
}
