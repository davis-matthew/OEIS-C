/*
 * A286499  Primes which divide a term of A073935.
 * https://oeis.org/A286499
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. a(n) lists in increasing order the
 *            primes p with p - 1 = q_1^e_1 * ... * q_k^e_k, where q_1 = 2 <
 *            q_2 < ... < q_k are primes and q_i - 1 = q_1^e_1 * ... *
 *            q_{i-1}^e_{i-1} (empty product = 1). The code walks this tree of
 *            chain products by depth-first search below a bound...
 * Range:     u8 n <= 9, u16 n <= 16, u32 n <= 24, u64 n <= 28, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A286499_res = 0;
static size_t A286499_cnt = 0, A286499_cap = 0;
static seq_t A286499_B;          /* bound on P, where p = P + 1 <= limit */
static seq_t A286499_max;        /* largest value of seq_t, if it has one */
static bool A286499_bounded = false;
static bool A286499_init = false;

static seq_t A286499_addm(seq_t x, seq_t y, seq_t m) {
    seq_t t = (seq_t)(m - y);
    if (x >= t) return (seq_t)(x - t);
    return (seq_t)(x + y);
}

static seq_t A286499_mulm(seq_t x, seq_t y, seq_t m) {
    x = (seq_t)(x % m);
    y = (seq_t)(y % m);
    if (!A286499_bounded || y == 0 || x <= (seq_t)(A286499_max / y))
        return (seq_t)((seq_t)(x * y) % m);
    seq_t r = (seq_t)0;
    while (y > 0) {
        if ((y & 1) != 0) r = A286499_addm(r, x, m);
        x = A286499_addm(x, x, m);
        y = (seq_t)(y >> 1);
    }
    return r;
}

static seq_t A286499_powm(seq_t b, seq_t e, seq_t m) {
    seq_t r = (seq_t)1;
    b = (seq_t)(b % m);
    while (e > 0) {
        if ((e & 1) != 0) r = A286499_mulm(r, b, m);
        e = (seq_t)(e >> 1);
        if (e > 0) b = A286499_mulm(b, b, m);
    }
    return r;
}

static bool A286499_isprime(seq_t n) {
    static const int sp[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    int i, j;
    if (n < 2) return false;
    for (i = 0; i < 12; ++i) {
        if (n == sp[i]) return true;
        if ((seq_t)(n % sp[i]) == 0) return false;
    }
    if (n < 1681) return true;
    seq_t d = (seq_t)(n - 1);
    int s = 0;
    while ((d & 1) == 0) { d = (seq_t)(d >> 1); ++s; }
    seq_t nm1 = (seq_t)(n - 1);
    for (i = 0; i < 12; ++i) {
        seq_t x = A286499_powm((seq_t)sp[i], d, n);
        if (x == 1 || x == nm1) continue;
        bool ok = false;
        for (j = 1; j < s; ++j) {
            x = A286499_mulm(x, x, n);
            if (x == nm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static void A286499_add(seq_t p) {
    if (A286499_cnt == A286499_cap) {
        size_t nc = A286499_cap ? A286499_cap * 2 : 64;
        if (A286499_res) A286499_res = mem_resize(seq_t, A286499_res, nc);
        else A286499_res = mem_new(seq_t, nc);
        A286499_cap = nc;
    }
    size_t i = A286499_cnt++;
    while (i > 0 && A286499_res[i - 1] > p) {
        A286499_res[i] = A286499_res[i - 1];
        --i;
    }
    A286499_res[i] = p;
}

static void A286499_dfs(seq_t P) {
    /* P <= A286499_B, so P + 1 does not overflow */
    seq_t p = (seq_t)(P + 1);
    if (!A286499_isprime(p)) return;
    A286499_add(p);
    seq_t Q = P;
    while (Q <= (seq_t)(A286499_B / p)) {
        Q = (seq_t)(Q * p);
        A286499_dfs(Q);
    }
}

seq_t a(idx_t n) {
    static seq_t L;
    if (n == 0) return (seq_t)0;
    if (!A286499_init) {
        seq_t m = (seq_t)0;
        m = (seq_t)(m - 1);
        if (m > 0) { A286499_bounded = true; A286499_max = m; }
        L = (seq_t)0;
        A286499_init = true;
    }
    if (L != 0 && A286499_cnt >= (size_t)n) return A286499_res[n - 1];
    for (;;) {
        if (L == 0) L = (seq_t)255;
        else {
            if (A286499_bounded && L == A286499_max) break;
            if (A286499_bounded && L > (seq_t)(A286499_max / 16)) L = A286499_max;
            else L = (seq_t)(L * 16);
        }
        A286499_B = (seq_t)(L - 1);
        A286499_cnt = 0;
        A286499_dfs((seq_t)1);
        if (A286499_cnt >= (size_t)n) return A286499_res[n - 1];
    }
    if (A286499_cnt >= (size_t)n) return A286499_res[n - 1];
    return (seq_t)0;
}
