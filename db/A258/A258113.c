/*
 * A258113  Decimal expansion of a constant related to A007660.
 * https://oeis.org/A258113
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of exp(c), where c = lim
 *            log(A007660(m))*phi^(-m) = (L(N) + L(N-1)/phi) * phi^(-(N-1)) /
 *            sqrt(5), with L(k) = log(A007660(k)), N large (this two-term
 *            form cancels the (-1/phi)^m component of the Fibonacci-like
 *            recurrence)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t A258113_u32;
typedef uint64_t A258113_u64;

static int A258113_W, A258113_FL;

static void A258113_zero(A258113_u32 *r) { for (int i = 0; i < A258113_W; i++) r[i] = 0; }
static int A258113_iszero(const A258113_u32 *r) {
    for (int i = 0; i < A258113_W; i++) if (r[i]) return 0;
    return 1;
}
static void A258113_copy(A258113_u32 *r, const A258113_u32 *a) { for (int i = 0; i < A258113_W; i++) r[i] = a[i]; }
static void A258113_add(A258113_u32 *r, const A258113_u32 *a) {
    A258113_u64 c = 0;
    for (int i = 0; i < A258113_W; i++) {
        A258113_u64 cur = (A258113_u64)r[i] + a[i] + c;
        r[i] = (A258113_u32)cur; c = cur >> 32;
    }
}
static void A258113_sub(A258113_u32 *r, const A258113_u32 *a) {
    A258113_u64 b = 0;
    for (int i = 0; i < A258113_W; i++) {
        A258113_u64 cur = (A258113_u64)r[i] - a[i] - b;
        r[i] = (A258113_u32)cur; b = (cur >> 32) & 1;
    }
}
static int A258113_cmp(const A258113_u32 *a, const A258113_u32 *b) {
    for (int i = A258113_W - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}
static void A258113_div_small(A258113_u32 *r, A258113_u32 d) {
    A258113_u64 rem = 0;
    for (int i = A258113_W - 1; i >= 0; i--) {
        A258113_u64 cur = (rem << 32) | r[i];
        r[i] = (A258113_u32)(cur / d);
        rem = cur % d;
    }
}
static void A258113_mul_small(A258113_u32 *r, A258113_u32 m) {
    A258113_u64 c = 0;
    for (int i = 0; i < A258113_W; i++) {
        A258113_u64 cur = (A258113_u64)r[i] * m + c;
        r[i] = (A258113_u32)cur; c = cur >> 32;
    }
}
static void A258113_mul(A258113_u32 *r, const A258113_u32 *a, const A258113_u32 *b) {
    int W = A258113_W, FL = A258113_FL;
    A258113_u32 *tmp = (A258113_u32 *)calloc((size_t)(2 * W + 1), sizeof(A258113_u32));
    for (int i = 0; i < W; i++) {
        A258113_u64 carry = 0;
        for (int j = 0; j < W; j++) {
            A258113_u64 cur = (A258113_u64)tmp[i + j] + (A258113_u64)a[i] * b[j] + carry;
            tmp[i + j] = (A258113_u32)cur; carry = cur >> 32;
        }
        tmp[i + W] = (A258113_u32)carry;
    }
    for (int k = 0; k < W; k++) r[k] = tmp[k + FL];
    free(tmp);
}

static int A258113_bn_mul(A258113_u32 *r, const A258113_u32 *a, int la, const A258113_u32 *b, int lb) {
    if (!la || !lb) return 0;
    for (int i = 0; i < la + lb; i++) r[i] = 0;
    for (int i = 0; i < la; i++) {
        A258113_u64 carry = 0;
        for (int j = 0; j < lb; j++) {
            A258113_u64 cur = (A258113_u64)r[i + j] + (A258113_u64)a[i] * b[j] + carry;
            r[i + j] = (A258113_u32)cur; carry = cur >> 32;
        }
        r[i + lb] = (A258113_u32)carry;
    }
    int l = la + lb;
    while (l > 0 && r[l - 1] == 0) l--;
    return l;
}

static int A258113_bitlen(const A258113_u32 *p, int l) {
    if (l == 0) return 0;
    int top = 0;
    A258113_u32 v = p[l - 1];
    while (v) { top++; v >>= 1; }
    return (l - 1) * 32 + top;
}

/* out = ln(p) for a big integer p >= 1 */
static void A258113_lnbig(A258113_u32 *out, const A258113_u32 *p, int l,
                          const A258113_u32 *ln2, const A258113_u32 *one) {
    int W = A258113_W, FL = A258113_FL;
    int B = A258113_bitlen(p, l);
    A258113_u32 *m = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *x = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *t1 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *t2 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *S = (A258113_u32 *)calloc((size_t)W, 4);
    for (int i = 0; i < B; i++) {
        if ((p[i / 32] >> (i % 32)) & 1) {
            int pos = 32 * FL - B + i;
            if (pos >= 0) m[pos / 32] |= (A258113_u32)1 << (pos % 32);
        }
    }
    A258113_copy(x, one);
    A258113_sub(x, m);
    A258113_copy(t1, x);
    for (A258113_u32 k = 1; !A258113_iszero(t1); k++) {
        A258113_copy(t2, t1);
        A258113_div_small(t2, k);
        A258113_add(S, t2);
        A258113_mul(t2, t1, x);
        A258113_copy(t1, t2);
    }
    A258113_copy(out, ln2);
    A258113_mul_small(out, (A258113_u32)B);
    A258113_sub(out, S);
    free(m); free(x); free(t1); free(t2); free(S);
}

static unsigned char *A258113_digits = NULL;
static int A258113_ndig = 0;

static void A258113_compute(int D) {
    int guard = 30;
    int bitsNeeded = (int)(((long)(D + guard) * 34) / 10) + 64;
    int FL = (bitsNeeded - 64) / 32 + 2;
    int W = FL + 2;
    A258113_FL = FL; A258113_W = W;
    int thr = 32 * FL + 64;
    int cap = 2 * (thr / 32) + 16;

    A258113_u32 *p0 = (A258113_u32 *)calloc((size_t)cap, 4);
    A258113_u32 *p1 = (A258113_u32 *)calloc((size_t)cap, 4);
    A258113_u32 *cu = (A258113_u32 *)calloc((size_t)cap, 4);
    int l0 = 0, l1 = 0, N = 1;
    for (;;) {
        int lc = A258113_bn_mul(cu, p1, l1, p0, l0);
        {
            int i = 0;
            if (lc == 0) { cu[0] = 1; lc = 1; }
            else {
                for (i = 0; i < lc; i++) { if (++cu[i] != 0) break; }
                if (i == lc) { cu[lc++] = 1; }
            }
        }
        A258113_u32 *t = p0; p0 = p1; l0 = l1; p1 = cu; l1 = lc; cu = t;
        N++;
        if (A258113_bitlen(p1, l1) > thr) break;
    }
    /* p1 = A007660(N), p0 = A007660(N-1) */

    A258113_u32 *one = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *ln2 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *t1 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *t2 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *L1 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *L0 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *ph = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *pw = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *y = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *s5 = (A258113_u32 *)calloc((size_t)W, 4);
    A258113_u32 *sum = (A258113_u32 *)calloc((size_t)W, 4);

    one[FL] = 1;

    /* ln2 = 2*atanh(1/3) */
    A258113_copy(t1, one);
    A258113_div_small(t1, 3);
    for (A258113_u32 k = 0; !A258113_iszero(t1); k++) {
        A258113_copy(t2, t1);
        A258113_div_small(t2, 2 * k + 1);
        A258113_add(ln2, t2);
        A258113_div_small(t1, 9);
    }
    A258113_add(ln2, ln2);

    A258113_lnbig(L1, p1, l1, ln2, one);
    A258113_lnbig(L0, p0, l0, ln2, one);

    /* ph = (sqrt5-1)/2 = 1/phi via bitwise search of x^2 + x <= 1 */
    for (int bit = 32 * FL - 1; bit >= 0; bit--) {
        ph[bit / 32] |= (A258113_u32)1 << (bit % 32);
        A258113_mul(t1, ph, ph);
        A258113_add(t1, ph);
        if (A258113_cmp(t1, one) > 0) ph[bit / 32] &= ~((A258113_u32)1 << (bit % 32));
    }
    /* s5 = sqrt5 = 2*ph + 1 */
    A258113_copy(s5, ph);
    A258113_add(s5, ph);
    A258113_add(s5, one);

    /* t1 = L(N) + ph*L(N-1) */
    A258113_mul(t1, L0, ph);
    A258113_add(t1, L1);
    /* pw = ph^(N-1) */
    A258113_copy(pw, one);
    for (int i = 0; i < N - 1; i++) {
        A258113_mul(t2, pw, ph);
        A258113_copy(pw, t2);
    }
    A258113_mul(t2, t1, pw);
    /* divide by sqrt5: multiply by sqrt5 then divide by 5 */
    A258113_mul(y, t2, s5);
    A258113_div_small(y, 5);

    /* exp(y) */
    A258113_copy(sum, one);
    A258113_copy(t1, one);
    for (A258113_u32 k = 1; ; k++) {
        A258113_mul(t2, t1, y);
        A258113_copy(t1, t2);
        A258113_div_small(t1, k);
        if (A258113_iszero(t1)) break;
        A258113_add(sum, t1);
    }

    unsigned char *dg = (unsigned char *)malloc((size_t)D);
    dg[0] = (unsigned char)sum[FL];
    for (int d = 1; d < D; d++) {
        A258113_u64 carry = 0;
        for (int i = 0; i < FL; i++) {
            A258113_u64 cur = (A258113_u64)sum[i] * 10 + carry;
            sum[i] = (A258113_u32)cur; carry = cur >> 32;
        }
        dg[d] = (unsigned char)carry;
    }
    if (A258113_digits) free(A258113_digits);
    A258113_digits = dg;
    A258113_ndig = D;

    free(p0); free(p1); free(cu);
    free(one); free(ln2); free(t1); free(t2); free(L1); free(L0);
    free(ph); free(pw); free(y); free(s5); free(sum);
    (void)A258113_zero;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (A258113_digits == NULL || n > (idx_t)A258113_ndig) {
        int D = (int)n;
        if (D < 150) D = 150;
        else D = D + D / 2;
        A258113_compute(D);
    }
    return (seq_t)A258113_digits[n - 1];
}
