/*
 * A120706  Permutation of natural numbers induced by the Catalan bijection
 *          gma120706 acting on the binary trees encoded by A014486/A063171.
 * https://oeis.org/A120706
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014486-rank of f(T_n), where T_n is the n-th binary tree
 *            (Dyck word A014486(n)) and f, with its inverse g, is defined
 *            recursively: f(()) = (), f((A . ())) = (() . f(A)), f((A . (B .
 *            C))) = ((f(A) . g(B)) . f(C)); g(()) = (), g((() . R)) = (g(R) .
 *            ()), g(((P . Q) . R)) = (g(P) . (f(Q) . g(...
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define GMA_MAXL 128

static uint64_t gma_N[GMA_MAXL + 2][GMA_MAXL + 3];
static int gma_init = 0;

static void gma_build(void)
{
    int r, b;
    if (gma_init) return;
    for (r = 0; r <= GMA_MAXL + 1; r++)
        for (b = 0; b <= GMA_MAXL + 2; b++)
            gma_N[r][b] = 0;
    gma_N[0][0] = 1;
    for (r = 1; r <= GMA_MAXL + 1; r++) {
        for (b = 0; b <= GMA_MAXL + 1; b++) {
            uint64_t v = gma_N[r - 1][b + 1];
            if (b > 0) v += gma_N[r - 1][b - 1];
            gma_N[r][b] = v;
        }
    }
    gma_init = 1;
}

/* index of the 0 matching the 1 at position l */
static int gma_match(const char *w, int l)
{
    int d = 0, i = l;
    for (;; i++) {
        d += w[i] ? 1 : -1;
        if (d == 0) break;
    }
    return i;
}

static void gma_g(const char *w, int l, int r, char *out, int *o);

/* f applied to w[l..r), appended to out */
static void gma_f(const char *w, int l, int r, char *out, int *o)
{
    int m, bl, q1e;
    if (l >= r) return;
    m = gma_match(w, l);
    if (m + 1 >= r) {
        /* (A . ()) -> (() . f(A)) */
        out[(*o)++] = 1;
        out[(*o)++] = 0;
        gma_f(w, l + 1, m, out, o);
        return;
    }
    /* (A . (Q1 . Q2)) -> ((f(A) . g(Q1)) . f(Q2)) */
    bl = m + 1;
    q1e = gma_match(w, bl);
    out[(*o)++] = 1;
    out[(*o)++] = 1;
    gma_f(w, l + 1, m, out, o);
    out[(*o)++] = 0;
    gma_g(w, bl + 1, q1e, out, o);
    out[(*o)++] = 0;
    gma_f(w, q1e + 1, r, out, o);
}

/* g = inverse of f, applied to w[l..r), appended to out */
static void gma_g(const char *w, int l, int r, char *out, int *o)
{
    int m, pm;
    if (l >= r) return;
    m = gma_match(w, l);
    if (m == l + 1) {
        /* (() . R) -> (g(R) . ()) */
        out[(*o)++] = 1;
        gma_g(w, m + 1, r, out, o);
        out[(*o)++] = 0;
        return;
    }
    /* ((P1 . P2) . R) -> (g(P1) . (f(P2) . g(R))) */
    pm = gma_match(w, l + 1);
    out[(*o)++] = 1;
    gma_g(w, l + 2, pm, out, o);
    out[(*o)++] = 0;
    out[(*o)++] = 1;
    gma_f(w, pm + 1, m, out, o);
    out[(*o)++] = 0;
    gma_g(w, m + 1, r, out, o);
}

seq_t a(idx_t n)
{
    char w[GMA_MAXL + 2], v[GMA_MAXL + 2];
    uint64_t m, cum = 0, idx, base;
    int k = 1, len, pos, bal, o;

    if (n == 0) return (seq_t)0;
    gma_build();
    m = (uint64_t)n - 1;
    for (;;) {
        uint64_t cat = gma_N[2 * k][0];
        if (cum + cat > m) break;
        cum += cat;
        k++;
    }
    base = cum;
    idx = m - cum;
    len = 2 * k;

    /* unrank */
    bal = 0;
    for (pos = 0; pos < len; pos++) {
        int rem = len - pos;
        uint64_t c0 = (bal > 0) ? gma_N[rem - 1][bal - 1] : 0;
        if (idx < c0) {
            w[pos] = 0;
            bal--;
        } else {
            idx -= c0;
            w[pos] = 1;
            bal++;
        }
    }

    o = 0;
    gma_f(w, 0, len, v, &o);

    /* rank */
    idx = 0;
    bal = 0;
    for (pos = 0; pos < len; pos++) {
        int rem = len - pos;
        if (v[pos]) {
            if (bal > 0) idx += gma_N[rem - 1][bal - 1];
            bal++;
        } else {
            bal--;
        }
    }
    return (seq_t)(base + idx + 1);
}
