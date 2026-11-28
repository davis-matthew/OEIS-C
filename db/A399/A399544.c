/*
 * A399544  Number of unlabeled Ferrers relations on an n-element set.
 * https://oeis.org/A399544
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n!)*Sum_{k=0..n} |Stirling1(n,k)|*A048163(k+1), where
 *            A048163(m) = Sum_{j=1..m} ((j-1)!)^2*Stirling2(m,j)^2. For
 *            fixed-width seq_t the numerator overflows, so the numerator is
 *            computed mod 2^512. Then 2^v2(n!) is divided out exactly and the
 *            result is multiplied by the inverse of the odd...
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A399544_L 8
typedef struct { uint64_t w[A399544_L]; } A399544_W;

static A399544_W A399544_from(uint64_t v)
{
    A399544_W r;
    int i;
    for (i = 0; i < A399544_L; i++) r.w[i] = 0;
    r.w[0] = v;
    return r;
}

static A399544_W A399544_mul(A399544_W a, A399544_W b)
{
    A399544_W r;
    int i, j;
    for (i = 0; i < A399544_L; i++) r.w[i] = 0;
    for (i = 0; i < A399544_L; i++) {
        unsigned __int128 carry = 0;
        for (j = 0; i + j < A399544_L; j++) {
            unsigned __int128 p = (unsigned __int128)a.w[i] * b.w[j]
                                  + r.w[i + j] + carry;
            r.w[i + j] = (uint64_t)p;
            carry = p >> 64;
        }
    }
    return r;
}

static A399544_W A399544_add(A399544_W a, A399544_W b)
{
    A399544_W r;
    unsigned __int128 carry = 0;
    int i;
    for (i = 0; i < A399544_L; i++) {
        unsigned __int128 s = (unsigned __int128)a.w[i] + b.w[i] + carry;
        r.w[i] = (uint64_t)s;
        carry = s >> 64;
    }
    return r;
}

/* 2 - y mod 2^512 */
static A399544_W A399544_two_minus(A399544_W y)
{
    A399544_W r;
    int i;
    for (i = 0; i < A399544_L; i++) r.w[i] = ~y.w[i];
    r = A399544_add(r, A399544_from(3)); /* ~y + 1 + 2 */
    return r;
}

static A399544_W A399544_shr(A399544_W a, unsigned e)
{
    A399544_W r;
    unsigned ws = e / 64, bs = e % 64;
    int i;
    for (i = 0; i < A399544_L; i++) {
        uint64_t lo = 0, hi = 0;
        if ((unsigned)i + ws < A399544_L) lo = a.w[i + ws];
        if ((unsigned)i + ws + 1 < A399544_L) hi = a.w[i + ws + 1];
        if (bs == 0) r.w[i] = lo;
        else r.w[i] = (lo >> bs) | (hi << (64 - bs));
    }
    return r;
}

static seq_t A399544_native(size_t N)
{
    A399544_W *b = (A399544_W *)malloc((N + 3) * sizeof(A399544_W));
    A399544_W *S = (A399544_W *)malloc((N + 3) * sizeof(A399544_W));
    A399544_W *f = (A399544_W *)malloc((N + 3) * sizeof(A399544_W));
    A399544_W *c = (A399544_W *)malloc((N + 3) * sizeof(A399544_W));
    size_t i, j, k, m;
    A399544_W zero = A399544_from(0);

    for (i = 0; i < N + 3; i++) { b[i] = zero; S[i] = zero; c[i] = zero; f[i] = zero; }
    f[0] = A399544_from(1);
    for (i = 1; i <= N + 1; i++) f[i] = A399544_mul(f[i - 1], A399544_from((uint64_t)i));

    S[0] = A399544_from(1);
    for (j = 1; j <= N + 1; j++) {
        for (k = j; k >= 1; k--)
            S[k] = A399544_add(A399544_mul(A399544_from((uint64_t)k), S[k]), S[k - 1]);
        S[0] = zero;
        A399544_W sum = zero;
        for (k = 1; k <= j; k++) {
            A399544_W t = A399544_mul(S[k], f[k - 1]);
            sum = A399544_add(sum, A399544_mul(t, t));
        }
        b[j] = sum;
    }

    c[0] = A399544_from(1);
    for (m = 1; m <= N; m++) {
        for (k = m; k >= 1; k--)
            c[k] = A399544_add(c[k - 1], A399544_mul(A399544_from((uint64_t)(m - 1)), c[k]));
        c[0] = zero;
    }

    A399544_W total = zero;
    for (k = 0; k <= N; k++)
        total = A399544_add(total, A399544_mul(c[k], b[k + 1]));

    /* n! = 2^e * odd */
    unsigned e = 0;
    A399544_W odd = A399544_from(1);
    for (i = 2; i <= N; i++) {
        uint64_t v = (uint64_t)i;
        while ((v & 1) == 0) { v >>= 1; e++; }
        odd = A399544_mul(odd, A399544_from(v));
    }
    total = A399544_shr(total, e);

    /* inverse of odd mod 2^512 by Newton iteration */
    A399544_W inv = odd;
    for (i = 0; i < 10; i++)
        inv = A399544_mul(inv, A399544_two_minus(A399544_mul(odd, inv)));

    A399544_W res = A399544_mul(total, inv);

    free(b); free(S); free(f); free(c);

    seq_t sh = (seq_t)4294967296ULL;
    seq_t r = (seq_t)res.w[1];
    r = r * sh;
    r = r * sh;
    r += (seq_t)res.w[0];
    return r;
}

static seq_t A399544_big(size_t N)
{
    seq_t *b = mem_new(seq_t, N + 3);
    seq_t *S = mem_new(seq_t, N + 3);
    seq_t *f = mem_new(seq_t, N + 3);
    seq_t *c = mem_new(seq_t, N + 3);
    size_t i, j, k, m;
    f[0] = 1;
    for (i = 1; i <= N + 1; i++) f[i] = f[i - 1] * (seq_t)i;

    S[0] = 1;
    for (j = 1; j <= N + 1; j++) {
        for (k = j; k >= 1; k--)
            S[k] = (seq_t)k * S[k] + S[k - 1];
        S[0] = 0;
        seq_t sum = 0;
        for (k = 1; k <= j; k++) {
            seq_t t = S[k] * f[k - 1];
            sum += t * t;
        }
        b[j] = sum;
    }

    c[0] = 1;
    for (m = 1; m <= N; m++) {
        for (k = m; k >= 1; k--)
            c[k] = c[k - 1] + (seq_t)(m - 1) * c[k];
        c[0] = 0;
    }

    seq_t total = 0;
    for (k = 0; k <= N; k++)
        total += c[k] * b[k + 1];
    total /= f[N];

    mem_free(b);
    mem_free(S);
    mem_free(f);
    mem_free(c);
    return total;
}

seq_t a(idx_t n)
{
    /* detect fixed-width seq_t: doubling 1 two hundred times wraps to 0 */
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x = (seq_t)(x + x);
    if (x == 0) return A399544_native((size_t)n);
    return A399544_big((size_t)n);
}
