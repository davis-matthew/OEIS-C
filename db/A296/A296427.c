/*
 * A296427  Decimal expansion of ratio-sum for A296257; see Comments.
 * https://oeis.org/A296427
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = floor(10^(n-2) * R) mod 10 for n >= 3 (a(2) = 7, the
 *            integer part), where R = Sum_{k>=1} |A296257(k)/A296257(k-1) -
 *            phi|, phi = (1+sqrt(5))/2. A296257: a(0)=1, a(1)=2,
 *            a(k)=a(k-1)+a(k-2)+b(k-2)^2, b(0)=3, a and b increasing
 *            complementary sequences. Computed with base-10^9 big-integer
 *            fixed...
 * Range:     u8 n <= 87, u16 n <= 87, u32 n <= 87, u64 n <= 87, u128 n <= 87,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#define RS_B 1000000000u

/* Knuth algorithm D long division, base 1e9; q has ul-vl+1 limbs; v top limb nonzero, ul >= vl */
static void rs_div(const uint32_t *u, size_t ul, const uint32_t *v, size_t vl,
                   uint32_t *q, uint32_t *un, uint32_t *vn) {
    if (vl == 1) {
        uint64_t rem = 0;
        for (size_t i = ul; i > 0; i--) {
            uint64_t c = rem * RS_B + u[i - 1];
            q[i - 1] = (uint32_t)(c / v[0]);
            rem = c % v[0];
        }
        return;
    }
    uint64_t d = RS_B / ((uint64_t)v[vl - 1] + 1);
    uint64_t carry = 0;
    for (size_t i = 0; i < ul; i++) {
        uint64_t t = (uint64_t)u[i] * d + carry;
        un[i] = (uint32_t)(t % RS_B);
        carry = t / RS_B;
    }
    un[ul] = (uint32_t)carry;
    carry = 0;
    for (size_t i = 0; i < vl; i++) {
        uint64_t t = (uint64_t)v[i] * d + carry;
        vn[i] = (uint32_t)(t % RS_B);
        carry = t / RS_B;
    }
    for (size_t jj = ul - vl + 1; jj > 0; jj--) {
        size_t j = jj - 1;
        uint64_t num = (uint64_t)un[j + vl] * RS_B + un[j + vl - 1];
        uint64_t qh = num / vn[vl - 1];
        uint64_t rh = num % vn[vl - 1];
        while (qh >= RS_B || qh * vn[vl - 2] > rh * RS_B + un[j + vl - 2]) {
            qh--;
            rh += vn[vl - 1];
            if (rh >= RS_B) break;
        }
        int64_t borrow = 0;
        uint64_t cr = 0;
        for (size_t i = 0; i < vl; i++) {
            uint64_t p = qh * vn[i] + cr;
            cr = p / RS_B;
            int64_t s = (int64_t)un[i + j] - borrow - (int64_t)(p % RS_B);
            if (s < 0) { s += RS_B; borrow = 1; } else borrow = 0;
            un[i + j] = (uint32_t)s;
        }
        int64_t s = (int64_t)un[j + vl] - borrow - (int64_t)cr;
        if (s < 0) { s += RS_B; borrow = 1; } else borrow = 0;
        un[j + vl] = (uint32_t)s;
        if (borrow) {
            qh--;
            uint64_t c = 0;
            for (size_t i = 0; i < vl; i++) {
                uint64_t t = (uint64_t)un[i + j] + vn[i] + c;
                un[i + j] = (uint32_t)(t % RS_B);
                c = t / RS_B;
            }
            un[j + vl] = (uint32_t)(((uint64_t)un[j + vl] + c) % RS_B);
        }
        q[j] = (uint32_t)qh;
    }
}

/* x += y over len limbs of x (y has ylen limbs); returns new used length (<= cap) */
static size_t rs_add(uint32_t *x, size_t xl, const uint32_t *y, size_t yl) {
    size_t L = xl > yl ? xl : yl;
    uint64_t c = 0;
    for (size_t i = 0; i < L; i++) {
        uint64_t t = c;
        if (i < xl) t += x[i];
        if (i < yl) t += y[i];
        x[i] = (uint32_t)(t % RS_B);
        c = t / RS_B;
    }
    if (c) { x[L] = (uint32_t)c; L++; }
    return L;
}

static size_t rs_add_u64(uint32_t *x, size_t xl, uint64_t v) {
    uint64_t c = v;
    size_t i = 0;
    while (c) {
        uint64_t t = c;
        if (i < xl) t += x[i];
        else x[i] = 0;
        x[i] = (uint32_t)(t % RS_B);
        c = t / RS_B;
        i++;
    }
    return i > xl ? i : xl;
}

static int rs_cmp(const uint32_t *a, const uint32_t *b, size_t L) {
    for (size_t i = L; i > 0; i--) {
        if (a[i - 1] < b[i - 1]) return -1;
        if (a[i - 1] > b[i - 1]) return 1;
    }
    return 0;
}

/* r = floor(num * 10^(9F) / den) into W limbs */
static void rs_ratio(const uint32_t *num, size_t nl, const uint32_t *den, size_t dl,
                     size_t F, size_t W, uint32_t *out,
                     uint32_t *ubuf, uint32_t *unb, uint32_t *vnb, uint32_t *qbuf) {
    while (nl > 1 && num[nl - 1] == 0) nl--;
    while (dl > 1 && den[dl - 1] == 0) dl--;
    size_t ul = nl + F;
    memset(ubuf, 0, F * sizeof(uint32_t));
    memcpy(ubuf + F, num, nl * sizeof(uint32_t));
    size_t ql = ul - dl + 1;
    rs_div(ubuf, ul, den, dl, qbuf, unb, vnb);
    for (size_t i = 0; i < W; i++) out[i] = (i < ql) ? qbuf[i] : 0;
}

static uint8_t *rs_digits = NULL;
static size_t rs_have = 0;

static void rs_compute(size_t n) {
    size_t P = n + 30;
    size_t F = P / 9 + 3;
    size_t W = F + 2;
    size_t cap = F + 24;
    size_t bufcap = cap + F + 4;

    uint32_t *ubuf = (uint32_t *)calloc(bufcap, sizeof(uint32_t));
    uint32_t *unb = (uint32_t *)calloc(bufcap + 2, sizeof(uint32_t));
    uint32_t *vnb = (uint32_t *)calloc(cap + 2, sizeof(uint32_t));
    uint32_t *qbuf = (uint32_t *)calloc(bufcap, sizeof(uint32_t));
    uint32_t *fa = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *fb = (uint32_t *)calloc(cap, sizeof(uint32_t));
    uint32_t *phi = (uint32_t *)calloc(W + 1, sizeof(uint32_t));
    uint32_t *r = (uint32_t *)calloc(W + 1, sizeof(uint32_t));
    uint32_t *S = (uint32_t *)calloc(W + 2, sizeof(uint32_t));
    uint32_t *cur = (uint32_t *)calloc(cap + 2, sizeof(uint32_t));
    uint32_t *prev = (uint32_t *)calloc(cap + 2, sizeof(uint32_t));
    uint32_t *tmp = (uint32_t *)calloc(cap + 2, sizeof(uint32_t));

    /* phi ~ Fib(m+1)/Fib(m) */
    size_t m = 24 * F + 100;
    size_t la = 1, lb = 1;
    fa[0] = 1; fb[0] = 1; /* fa = F(k), fb = F(k+1) with k = 1 */
    for (size_t k = 1; k < m; k++) {
        /* (fa, fb) -> (fb, fa+fb) */
        size_t ln = rs_add(fa, la, fb, lb);
        uint32_t *t = fa; fa = fb; fb = t;
        la = lb; lb = ln;
    }
    rs_ratio(fb, lb, fa, la, F, W, phi, ubuf, unb, vnb, qbuf);

    /* main sum */
    size_t cl = 1, pl = 1;
    prev[0] = 1; cur[0] = 2;
    uint64_t sm[2] = {1, 2};
    (void)sm;
    uint64_t *small_a = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)1024);
    size_t small_cnt = 0, small_ptr = 0;
    small_a[small_cnt++] = 1;
    small_a[small_cnt++] = 2;
    bool small_ok = true;
    uint64_t bc = 2; /* last b candidate; first b is 3 */
    uint64_t N = 44 * (uint64_t)F + 300;

    for (uint64_t k = 1; k <= N; k++) {
        rs_ratio(cur, cl, prev, pl, F, W, r, ubuf, unb, vnb, qbuf);
        /* |r - phi| added to S */
        const uint32_t *hi = r, *lo = phi;
        if (rs_cmp(r, phi, W) < 0) { hi = phi; lo = r; }
        int64_t borrow = 0;
        uint64_t c = 0;
        for (size_t i = 0; i < W; i++) {
            int64_t v = (int64_t)hi[i] - (int64_t)lo[i] - borrow;
            if (v < 0) { v += RS_B; borrow = 1; } else borrow = 0;
            uint64_t t = (uint64_t)v + S[i] + c;
            S[i] = (uint32_t)(t % RS_B);
            c = t / RS_B;
        }
        S[W] = (uint32_t)((uint64_t)S[W] + c);

        /* next b */
        uint64_t b;
        for (;;) {
            bc++;
            while (small_ptr < small_cnt && small_a[small_ptr] < bc) small_ptr++;
            if (small_ptr < small_cnt && small_a[small_ptr] == bc) continue;
            break;
        }
        b = bc;
        /* a(k+1) = cur + prev + b^2 */
        memcpy(tmp, prev, pl * sizeof(uint32_t));
        size_t tl = rs_add(tmp, pl, cur, cl);
        tl = rs_add_u64(tmp, tl, b * b);
        uint32_t *t2 = prev; prev = cur; cur = tmp; tmp = t2;
        pl = cl; cl = tl;
        if (small_ok && cl <= 1 && cur[0] < 1000000000u && small_cnt < 1024) {
            small_a[small_cnt++] = cur[0];
        } else if (small_ok && cl == 2 && small_cnt < 1024) {
            small_a[small_cnt++] = (uint64_t)cur[1] * RS_B + cur[0];
            if (cur[1] > 1000000u) small_ok = false;
        } else {
            small_ok = false;
        }
    }

    size_t total = 1 + 9 * F;
    uint8_t *out = (uint8_t *)malloc(total);
    out[0] = (uint8_t)S[F];
    for (size_t idx = 0; idx < 9 * F; idx++) {
        size_t limb = F - 1 - idx / 9;
        unsigned pos = (unsigned)(idx % 9);
        uint32_t v = S[limb];
        for (unsigned z = 0; z < 8 - pos; z++) v /= 10;
        out[1 + idx] = (uint8_t)(v % 10);
    }
    free(rs_digits);
    rs_digits = out;
    rs_have = P + 1;

    free(ubuf); free(unb); free(vnb); free(qbuf); free(fa); free(fb);
    free(phi); free(r); free(S); free(cur); free(prev); free(tmp); free(small_a);
}

seq_t a(idx_t n) {
    if (n < 2) return 0;
    size_t k = (size_t)(n - 2);
    if (k + 1 > rs_have) {
        size_t M = rs_have * 2;
        if (M < (size_t)n + 20) M = (size_t)n + 20;
        if (M < 64) M = 64;
        rs_compute(M);
    }
    return (seq_t)rs_digits[k];
}
