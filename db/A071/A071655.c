/*
 * A071655  Permutation of natural numbers induced by the automorphism
 *          robr_car_cdr! acting on the parenthesizations encoded by A014486.
 * https://oeis.org/A071655
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014486-index of f(T_n), where T_n is the tree that
 *            A014486(n) encodes (as the Dyck word 1 A 0 B = cons(A,B)), and
 *            f(()) = (), f(cons((),B)) = cons(B,()), f(cons(cons(A1,A2),B)) =
 *            cons(f(A1), f(cons(A2,B))) (robr at the root, then recurse into
 *            car and cdr)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *rc_words = NULL;
static size_t rc_size = 0, rc_cap = 0;
static int rc_next_k = 1;

static void rc_push(uint64_t v)
{
    if (rc_size >= rc_cap) {
        size_t nc = rc_cap ? rc_cap * 2 : 64;
        uint64_t *p = (uint64_t *)realloc(rc_words, nc * sizeof(uint64_t));
        if (!p) return;
        rc_words = p;
        rc_cap = nc;
    }
    rc_words[rc_size++] = v;
}

static void rc_gen(int L, int pos, int ones, int zeros, uint64_t cur)
{
    if (pos == L) { rc_push(cur); return; }
    if (zeros < ones && zeros < L / 2)
        rc_gen(L, pos + 1, ones, zeros + 1, cur << 1);
    if (ones < L / 2)
        rc_gen(L, pos + 1, ones + 1, zeros, (cur << 1) | 1);
}

static void rc_ensure(size_t n)
{
    if (rc_size == 0) rc_push(0);
    while (rc_size <= n && rc_next_k <= 31) {
        rc_gen(2 * rc_next_k, 1, 1, 0, 1);
        rc_next_k++;
    }
}

/* index of the matching close paren for the open paren at w[0] */
static int rc_match(const char *w)
{
    int d = 0, i = 0;
    for (;; i++) {
        d += (w[i] == 1) ? 1 : -1;
        if (d == 0) return i;
    }
}

static int rc_app(char *out, int pos, const char *s, int len)
{
    int i;
    for (i = 0; i < len; i++) out[pos + i] = s[i];
    return pos + len;
}

static int rc_tr(const char *w, int len, char *out)
{
    int m, p = 0;
    const char *X, *B;
    int xlen, blen;
    if (len == 0) return 0;
    m = rc_match(w);
    X = w + 1; xlen = m - 1;
    B = w + m + 1; blen = len - m - 1;
    if (xlen == 0) {
        /* cons((), B) -> cons(B, ()) */
        out[p++] = 1;
        p = rc_app(out, p, B, blen);
        out[p++] = 0;
        return p;
    } else {
        int m2 = rc_match(X);
        const char *A1 = X + 1; int a1len = m2 - 1;
        const char *A2 = X + m2 + 1; int a2len = xlen - m2 - 1;
        char tmp[80], sub[80];
        int tlen = 0, slen;
        /* tmp = cons(A2, B) */
        tmp[tlen++] = 1;
        tlen = rc_app(tmp, tlen, A2, a2len);
        tmp[tlen++] = 0;
        tlen = rc_app(tmp, tlen, B, blen);

        out[p++] = 1;
        slen = rc_tr(A1, a1len, sub);
        p = rc_app(out, p, sub, slen);
        out[p++] = 0;
        slen = rc_tr(tmp, tlen, sub);
        p = rc_app(out, p, sub, slen);
        return p;
    }
}

seq_t a(idx_t n)
{
    char in[80], out[80];
    uint64_t w, r = 0;
    int len = 0, i, olen;
    size_t lo, hi;

    rc_ensure((size_t)n);
    w = rc_words[n];
    if (w == 0) return (seq_t)0;

    {
        uint64_t t = w;
        while (t) { len++; t >>= 1; }
    }
    for (i = 0; i < len; i++)
        in[i] = (char)((w >> (len - 1 - i)) & 1);

    olen = rc_tr(in, len, out);
    for (i = 0; i < olen; i++)
        r = (r << 1) | (uint64_t)out[i];

    lo = 0; hi = rc_size;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (rc_words[mid] < r) lo = mid + 1; else hi = mid;
    }
    return (seq_t)lo;
}
