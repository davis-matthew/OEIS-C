/*
 * A191280  a(0)=1; for n>0, p2(n)+Sum(binomial(2*k,k)*p2(n-k)/2,k=1..n-1)
 *          where p2 = A002995, the number of unlabeled planar trees on n
 *          nodes.
 * https://oeis.org/A191280
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1; a(n) = P(n) + Sum_{k=1..n-1} binomial(2k,k)*P(n-k)/2 for
 *            n>0, where P(m) = A002995(m+1) (the data matches this index
 *            shift of the A002995 term)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   central_binomial, mem, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/central_binomial.h"
#include "../utils/totient_u64.h"
#include "../utils/mem.h"

static seq_t a2995_big(idx_t n) {
    idx_t m = n - 1, d;
    seq_t S = 0, cm;
    for (d = 1; d <= m; d++)
        if (m % d == 0)
            S += (seq_t)totient_u64(m / d) * central_binomial(d);
    cm = central_binomial(m) / (seq_t)(m + 1);
    S -= cm * (seq_t)m;
    if (n % 2 == 0) {
        idx_t k = n / 2 - 1;
        S += central_binomial(k) / (seq_t)(k + 1) * (seq_t)m;
    }
    return S / ((seq_t)m * 2);
}

static int a2995_is_fixed(void) {
    seq_t z = 0;
    z -= 1;
    return z > 0;
}

typedef struct { seq_t q; uint64_t r; } a2995_qr;

static a2995_qr a2995_add(a2995_qr x, a2995_qr y, uint64_t D) {
    a2995_qr s;
    s.q = x.q + y.q;
    s.r = x.r + y.r;
    if (s.r >= D) { s.r -= D; s.q += 1; }
    return s;
}

static a2995_qr a2995_sub(a2995_qr x, a2995_qr y, uint64_t D) {
    a2995_qr s;
    s.q = x.q - y.q;
    if (x.r < y.r) { s.r = x.r + D - y.r; s.q -= 1; }
    else s.r = x.r - y.r;
    return s;
}

static a2995_qr a2995_mulc(a2995_qr x, uint64_t c, uint64_t D) {
    a2995_qr s;
    uint64_t t = x.r * c;
    s.q = x.q * c + (seq_t)(t / D);
    s.r = t % D;
    return s;
}

static seq_t a2995_fixed(idx_t n) {
    idx_t m = n - 1;
    uint64_t D = 2 * (uint64_t)m;
    idx_t k = n / 2 - 1, r, j;
    int even = (n % 2 == 0);
    a2995_qr zero, S, catm, catk;
    a2995_qr *prev = mem_new(a2995_qr, (size_t)(m + 3));
    a2995_qr *cur = mem_new(a2995_qr, (size_t)(m + 3));
    a2995_qr *tmp;
    zero.q = 0; zero.r = 0;
    S = zero; catm = zero; catk = zero;
    prev[0].q = 0; prev[0].r = 1;
    for (r = 1; r <= 2 * m; r++) {
        idx_t Lr = r / 2 + 1, Lp = (r - 1) / 2 + 1;
        if (Lr > r) Lr = r;
        if (Lp > r - 1) Lp = r - 1;
        for (j = 0; j <= Lr; j++) {
            a2995_qr left, right;
            if (j == 0) left = zero;
            else left = (j - 1 > Lp) ? prev[r - j] : prev[j - 1];
            if (j > r - 1) right = zero;
            else right = (j > Lp) ? prev[r - 1 - j] : prev[j];
            cur[j] = a2995_add(left, right, D);
        }
        if (r % 2 == 0) {
            idx_t d = r / 2;
            if (m % d == 0)
                S = a2995_add(S, a2995_mulc(cur[d], totient_u64(m / d), D), D);
            if (even && d == k)
                catk = a2995_sub(cur[d], cur[d + 1], D);
            if (d == m)
                catm = a2995_sub(cur[d], cur[d + 1], D);
        }
        tmp = prev; prev = cur; cur = tmp;
    }
    S = a2995_sub(S, a2995_mulc(catm, m, D), D);
    if (even) S = a2995_add(S, a2995_mulc(catk, m, D), D);
    mem_free(prev);
    mem_free(cur);
    return S.q;
}

static seq_t A002995_a(idx_t n) {
    if (n <= 3) return 1;
    if (a2995_is_fixed()) return a2995_fixed(n);
    return a2995_big(n);
}

seq_t a(idx_t n) {
    idx_t k;
    seq_t s;
    if (n == 0) return 1;
    s = A002995_a(n + 1);
    for (k = 1; k + 1 <= n; k++)
        s += central_binomial(k) / 2 * A002995_a(n - k + 1);
    return s;
}
