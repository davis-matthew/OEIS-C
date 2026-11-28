/*
 * A082359  Permutation of natural numbers: composition of permutations
 *          A074683 and A057163.
 * https://oeis.org/A082359
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A074683(A057163(n))
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

typedef unsigned __int128 a074683_u128;

static a074683_u128 a074683_D[82][83];
static a074683_u128 a074683_G[41][43];
static int a074683_ready = 0;
static int a074683_w[96];
static int a074683_mt[96];
static int a074683_dig[48];
static int a074683_nd;
static const int a074683_wt[4] = { -1, 0, 0, 1 };

static void a074683_init(void)
{
    int r, b, l;
    if (a074683_ready) return;
    a074683_D[0][0] = 1;
    for (r = 1; r <= 81; ++r)
        for (b = 0; b <= 81; ++b) {
            a074683_u128 v = a074683_D[r - 1][b + 1];
            if (b > 0) v += a074683_D[r - 1][b - 1];
            a074683_D[r][b] = v;
        }
    a074683_G[0][0] = 1;
    for (l = 1; l <= 40; ++l)
        for (b = 0; b <= 41; ++b) {
            a074683_u128 v = a074683_G[l - 1][b + 1] + a074683_G[l - 1][b] * 2;
            if (b > 0) v += a074683_G[l - 1][b - 1];
            a074683_G[l][b] = v;
        }
    a074683_ready = 1;
}

static void a074683_enc(int lo, int hi)
{
    int m, dgt;
    if (lo >= hi) return;
    m = a074683_mt[lo];
    dgt = ((m > lo + 1) ? 1 : 0) + ((hi > m + 1) ? 2 : 0);
    a074683_dig[a074683_nd++] = dgt;
    a074683_enc(lo + 1, m);
    a074683_enc(m + 1, hi);
}

static seq_t a074683_conv(a074683_u128 v)
{
    uint64_t hi = (uint64_t)(v >> 64);
    uint64_t lo = (uint64_t)v;
    seq_t r = (seq_t)0;
    if (hi != 0) {
        r = (seq_t)hi;
        r = r * (seq_t)4294967296ULL;
        r = r * (seq_t)4294967296ULL;
    }
    r = r + (seq_t)lo;
    return r;
}

static seq_t A074683_a(a074683_u128 n)
{
    a074683_u128 idx = n, base = 0, cat = 0, rank = 0;
    int k = 0, pos, bal, i, d, L, top;
    int stk[96];

    a074683_init();
    for (k = 0; k < 40; ++k) {
        cat = a074683_D[2 * k][0];
        if (idx < cat) break;
        idx -= cat;
        base += cat;
    }
    if (k <= 1) return a074683_conv(base);

    bal = 0;
    for (pos = 0; pos < 2 * k; ++pos) {
        int rem = 2 * k - pos;
        a074683_u128 c0 = (bal > 0) ? a074683_D[rem - 1][bal - 1] : 0;
        if (idx < c0) { a074683_w[pos] = 0; bal--; }
        else { idx -= c0; a074683_w[pos] = 1; bal++; }
    }
    top = 0;
    for (i = 0; i < 2 * k; ++i) {
        if (a074683_w[i]) stk[top++] = i;
        else { int o = stk[--top]; a074683_mt[o] = i; }
    }
    a074683_nd = 0;
    a074683_enc(0, 2 * k);
    L = a074683_nd - 1;

    bal = 0;
    for (pos = 0; pos < L; ++pos) {
        int rem = L - pos - 1;
        for (d = 0; d < a074683_dig[pos]; ++d) {
            int nb = bal + a074683_wt[d];
            if (nb >= 0 && nb <= 41) rank += a074683_G[rem][nb];
        }
        bal += a074683_wt[a074683_dig[pos]];
    }
    return a074683_conv(base + rank);
}

static int a082359_w[96];
static int a082359_m[96];
static int a082359_o[96];
static int a082359_on;

/* reflect binary tree: word 1 L 0 R -> 1 R' 0 L' */
static void a082359_emit(int lo, int hi)
{
    int m;
    if (lo >= hi) return;
    m = a082359_m[lo];
    a082359_o[a082359_on++] = 1;
    a082359_emit(m + 1, hi);
    a082359_o[a082359_on++] = 0;
    a082359_emit(lo + 1, m);
}

seq_t a(idx_t n)
{
    a074683_u128 idx = (a074683_u128)n, base = 0, cat, r2 = 0;
    int k, pos, bal, i, top;
    int stk[96];

    a074683_init();
    for (k = 0; k < 40; ++k) {
        cat = a074683_D[2 * k][0];
        if (idx < cat) break;
        idx -= cat;
        base += cat;
    }
    if (k <= 1) return A074683_a(base + idx);

    /* unrank Dyck word */
    bal = 0;
    for (pos = 0; pos < 2 * k; ++pos) {
        int rem = 2 * k - pos;
        a074683_u128 c0 = (bal > 0) ? a074683_D[rem - 1][bal - 1] : 0;
        if (idx < c0) { a082359_w[pos] = 0; bal--; }
        else { idx -= c0; a082359_w[pos] = 1; bal++; }
    }
    top = 0;
    for (i = 0; i < 2 * k; ++i) {
        if (a082359_w[i]) stk[top++] = i;
        else { int o = stk[--top]; a082359_m[o] = i; }
    }
    a082359_on = 0;
    a082359_emit(0, 2 * k);

    /* rank reflected word (inverse of unranking above) */
    bal = 0;
    for (pos = 0; pos < 2 * k; ++pos) {
        int rem = 2 * k - pos;
        if (a082359_o[pos]) {
            if (bal > 0) r2 += a074683_D[rem - 1][bal - 1];
            bal++;
        } else {
            bal--;
        }
    }
    return A074683_a(base + r2);
}
