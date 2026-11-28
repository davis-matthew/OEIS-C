/*
 * A071659  Permutation of natural numbers induced by the automorphism
 *          car_cdr_robr! acting on the parenthesizations encoded by A014486.
 * https://oeis.org/A071659
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank in A014486 of f(A014486(n)), where a Dyck word
 *            "(A)B" is read as the binary tree c(A,B) and nil is the empty
 *            word. f(nil) = nil, f(c(nil,B)) = c(B,nil), and for A nonempty
 *            with f(A) = c(P,Q), f(c(A,B)) = c(P, c(Q, f(B))). This is the
 *            automorphism car_cdr_robr!
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>

#define CCR_MAXK 33
#define CCR_DM (2 * CCR_MAXK + 2)

static unsigned long long ccr_D[CCR_DM][CCR_DM + 1];
static unsigned long long ccr_cat[CCR_MAXK + 1];
static int ccr_ready = 0;

static int ccr_L[8192], ccr_R[8192], ccr_cnt;

static int ccr_mk(int a, int b)
{
    ccr_L[ccr_cnt] = a;
    ccr_R[ccr_cnt] = b;
    return ccr_cnt++;
}

static void ccr_init(void)
{
    int m, h;
    if (ccr_ready) return;
    for (m = 0; m < CCR_DM; m++)
        for (h = 0; h <= CCR_DM; h++)
            ccr_D[m][h] = 0;
    ccr_D[0][0] = 1;
    for (m = 1; m < CCR_DM; m++) {
        for (h = 0; h < CCR_DM; h++) {
            unsigned long long v = ccr_D[m - 1][h + 1];
            if (h > 0) v += ccr_D[m - 1][h - 1];
            ccr_D[m][h] = v;
        }
    }
    for (m = 0; m <= CCR_MAXK; m++)
        ccr_cat[m] = ccr_D[2 * m][0];
    ccr_ready = 1;
}

static char ccr_w[2 * CCR_MAXK + 4];
static int ccr_wp, ccr_wlen;

static int ccr_parse(void)
{
    int A, B;
    if (ccr_wp >= ccr_wlen || ccr_w[ccr_wp] == ')') return 0;
    ccr_wp++; /* '(' */
    A = ccr_parse();
    ccr_wp++; /* ')' */
    B = ccr_parse();
    return ccr_mk(A, B);
}

static void ccr_emit(int t)
{
    if (t == 0) return;
    ccr_w[ccr_wlen++] = '(';
    ccr_emit(ccr_L[t]);
    ccr_w[ccr_wlen++] = ')';
    ccr_emit(ccr_R[t]);
}

static int ccr_f(int t)
{
    int A, B, fa, fb;
    if (t == 0) return 0;
    A = ccr_L[t];
    B = ccr_R[t];
    if (A == 0) return ccr_mk(B, 0);
    fa = ccr_f(A);
    fb = ccr_f(B);
    {
        int q = ccr_mk(ccr_R[fa], fb);
        return ccr_mk(ccr_L[fa], q);
    }
}

seq_t a(idx_t n)
{
    unsigned long long rem, base, r;
    int k, i, h, root, len;

    ccr_init();
    rem = (unsigned long long)n;
    k = 0;
    while (k < CCR_MAXK && rem >= ccr_cat[k]) {
        rem -= ccr_cat[k];
        k++;
    }
    if (k == 0) return (seq_t)0;

    /* unrank */
    len = 2 * k;
    h = 0;
    r = rem;
    for (i = 0; i < len; i++) {
        int m = len - i - 1;
        if (h > 0) {
            unsigned long long c = ccr_D[m][h - 1];
            if (r < c) {
                ccr_w[i] = ')';
                h--;
                continue;
            }
            r -= c;
        }
        ccr_w[i] = '(';
        h++;
    }
    ccr_wlen = len;
    ccr_wp = 0;
    ccr_cnt = 1;
    root = ccr_parse();

    root = ccr_f(root);

    ccr_wlen = 0;
    ccr_emit(root);

    /* rank */
    r = 0;
    h = 0;
    for (i = 0; i < len; i++) {
        int m = len - i - 1;
        if (ccr_w[i] == '(') {
            if (h > 0) r += ccr_D[m][h - 1];
            h++;
        } else {
            h--;
        }
    }
    base = 0;
    for (i = 0; i < k; i++) base += ccr_cat[i];
    return (seq_t)(base + r);
}
