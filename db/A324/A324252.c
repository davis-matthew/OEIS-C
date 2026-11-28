/*
 * A324252  Triangle T(n, k) read by rows from upwards antidiagonals of array
 *          A, where A(n, k) is the number of families (also called classes)
 *          of proper solutions of the Pell equation x^2 - D(n)*y^2 = k, for k
 *          >= 1.
 * https://oeis.org/A324252
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(n,k) = number of classes (mod units of norm 1) of primitive
 *            solutions of x^2 - D(n)*y^2 = -k, D(n) = A000037(n); the listed
 *            terms match this (x^2 - D*y^2 = -k) reading. T(n,k) =
 *            A(n-k+1,k). Computed as the number of b mod k with b^2 == D (mod
 *            k) such that the form [-k,2b,(D-b^2)/k] is properly...
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef long long ll_t;

static ll_t pellA_s;      /* floor(sqrt(Delta)) */
static ll_t pellA_Delta;  /* 4*D */

static ll_t pellA_abs(ll_t x) { return x < 0 ? -x : x; }

static bool pellA_reduced(ll_t a, ll_t b)
{
    ll_t s = pellA_s, aa = 2 * pellA_abs(a);
    return b > 0 && b <= s && aa >= s - b + 1 && aa <= s + b;
}

static void pellA_rho(ll_t *pa, ll_t *pb, ll_t *pc)
{
    ll_t a = *pa, b = *pb, c = *pc;
    (void)a;
    ll_t ac = pellA_abs(c);
    ll_t m = 2 * ac;
    ll_t t = ((-b) % m + m) % m;
    ll_t r;
    if (ac > pellA_s) {
        r = t;
        if (r > ac) r -= m;
    } else {
        ll_t diff = pellA_s - t;
        ll_t q = diff >= 0 ? diff / m : -((-diff + m - 1) / m);
        r = t + q * m;
    }
    ll_t nc = (r * r - pellA_Delta) / (4 * c);
    *pa = c;
    *pb = r;
    *pc = nc;
}

static void pellA_reduce(ll_t *a, ll_t *b, ll_t *c)
{
    int guard = 0;
    while (!pellA_reduced(*a, *b) && guard < 100000) {
        pellA_rho(a, b, c);
        guard++;
    }
}

static uint64_t pellA_isqrt(uint64_t x)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static seq_t pellA_count(uint64_t row, uint64_t k)
{
    /* D = A000037(row) */
    uint64_t r = pellA_isqrt(row);
    uint64_t kk = r;
    if (r * (r + 1) < row) kk = r + 1;
    ll_t D = (ll_t)(row + kk);

    pellA_Delta = 4 * D;
    pellA_s = (ll_t)pellA_isqrt((uint64_t)pellA_Delta);

    /* reduced principal form and its cycle start */
    ll_t fa = 1, fb = 0, fc = -D;
    pellA_reduce(&fa, &fb, &fc);

    ll_t K = (ll_t)k;
    seq_t count = 0;
    for (ll_t b = 0; b < K; b++) {
        ll_t num = D - b * b;
        if (num % K != 0) continue;
        ll_t ga = -K, gb = 2 * b, gc = num / K;
        pellA_reduce(&ga, &gb, &gc);
        if (!pellA_reduced(ga, gb)) continue;
        /* walk cycle of F */
        ll_t xa = fa, xb = fb, xc = fc;
        bool found = false;
        int guard = 0;
        do {
            if (xa == ga && xb == gb) { found = true; break; }
            pellA_rho(&xa, &xb, &xc);
            guard++;
        } while (!(xa == fa && xb == fb) && guard < 1000000);
        if (found) count++;
    }
    return count;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 0;
    uint64_t d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t j = N - d * (d - 1) / 2; /* 1..d */
    uint64_t k = j;
    uint64_t row = d - j + 1;
    return pellA_count(row, k);
}
