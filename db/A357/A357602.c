/*
 * A357602  a(n) is the number of n-gons in A000940 that are asymmetric.
 * https://oeis.org/A357602
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/(4n^2)) * Sum over subgroups K of D_n of mu(1,K)*T(K),
 *            where T(K)/(2n) is the number of Hamiltonian cycles of K_n on
 *            Z_n fixed by K (mu(1,C_d)=mu(d), mu(1,D_d)=-d*mu(d)). This
 *            counts the n-gons of A000940 with trivial symmetry group, i.e.
 *            a(n) = A000940(n) - A342533(n)
 * Range:     u8 n <= 8, u16 n <= 10, u32 n <= 15, u64 n <= 23, u128 n <= 36,
 *            big any n
 * Validated: full, pass, 98 terms through n = 100 (2026-11-26)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

typedef struct {
    seq_t q;
    uint64_t r;
} a357_T;

typedef struct {
    seq_t Qp, Qn;
    uint64_t Rp, Rn;
} a357_Acc;

static void a357_init(a357_T *t)
{
    t->q = 0;
    t->r = 1;
}

/* value = q + r/D ; multiply by c */
static void a357_mulc(a357_T *t, uint64_t c, uint64_t D)
{
    unsigned __int128 x = (unsigned __int128)t->r * c;
    t->q = t->q * c + (seq_t)(uint64_t)(x / D);
    t->r = (uint64_t)(x % D);
}

static void a357_fact(a357_T *t, uint64_t k, uint64_t D)
{
    uint64_t i;
    for (i = 2; i <= k; i++) a357_mulc(t, i, D);
}

static void a357_pow(a357_T *t, uint64_t b, uint64_t e, uint64_t D)
{
    uint64_t i;
    for (i = 0; i < e; i++) a357_mulc(t, b, D);
}

static void a357_add(a357_Acc *A, int sign, const a357_T *t)
{
    if (sign > 0) {
        A->Qp += t->q;
        A->Rp += t->r;
    } else {
        A->Qn += t->q;
        A->Rn += t->r;
    }
}

static int a357_mu(uint64_t n)
{
    int res = 1;
    uint64_t p;
    for (p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            res = -res;
        }
    }
    if (n > 1) res = -res;
    return res;
}

static void a357_refl_big(a357_Acc *A, int sign, uint64_t d, uint64_t N, uint64_t m,
                          uint64_t phi, uint64_t count, uint64_t fc, uint64_t D)
{
    a357_T t;
    uint64_t nc = (N % 2 == 1) ? N : N / 2;
    uint64_t f = (m - fc) / 2;
    a357_init(&t);
    a357_mulc(&t, count, D);
    a357_mulc(&t, d, D);
    a357_mulc(&t, phi, D);
    a357_mulc(&t, nc, D);
    a357_fact(&t, f, D);
    a357_pow(&t, 2 * d, f, D);
    if (d % 2 == 0) a357_pow(&t, 2, fc, D);
    else a357_fact(&t, fc, D);
    a357_add(A, sign, &t);
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t D = 4 * N * N;
    a357_Acc A;
    uint64_t d;
    A.Qp = 0;
    A.Qn = 0;
    A.Rp = 0;
    A.Rn = 0;

    for (d = 1; d <= N; d++) {
        uint64_t m, phi;
        int mu;
        if (N % d != 0) continue;
        mu = a357_mu(d);
        if (mu == 0) continue;
        m = N / d;
        phi = totient_u64(d);

        /* rotation subgroup C_d */
        {
            a357_T t;
            a357_init(&t);
            a357_mulc(&t, phi, D);
            a357_fact(&t, m, D);
            a357_pow(&t, d, m, D);
            a357_add(&A, mu, &t);
            if (d == 2) {
                a357_T u;
                a357_init(&u);
                a357_mulc(&u, N / 2, D);
                a357_fact(&u, N / 2, D);
                a357_pow(&u, 2, N / 2, D);
                a357_add(&A, mu, &u);
            }
        }

        /* dihedral subgroups, coefficient -d*mu(d) */
        {
            int sign = (mu > 0) ? -1 : 1;
            if (d == 1) {
                if (N % 2 == 1) {
                    uint64_t k = (N - 1) / 2;
                    a357_T t;
                    a357_init(&t);
                    a357_mulc(&t, N, D);
                    a357_mulc(&t, N, D);
                    a357_fact(&t, k, D);
                    a357_pow(&t, 2, k, D);
                    a357_add(&A, sign, &t);
                } else {
                    uint64_t k = N / 2;
                    a357_T t, u;
                    a357_init(&t);
                    a357_mulc(&t, k, D);
                    a357_fact(&t, k, D);
                    a357_pow(&t, 2, k, D);
                    a357_add(&A, sign, &t);
                    a357_init(&u);
                    a357_mulc(&u, k, D);
                    a357_mulc(&u, k + 1, D);
                    a357_fact(&u, k, D);
                    a357_pow(&u, 2, k, D);
                    a357_add(&A, sign, &u);
                }
            } else if (d == 2) {
                if (m % 2 == 0) {
                    uint64_t f;
                    a357_T t, u;
                    f = (N - 4) / 4;
                    a357_init(&t);
                    a357_mulc(&t, m / 2, D);
                    a357_mulc(&t, m, D);
                    a357_fact(&t, f, D);
                    a357_pow(&t, 4, f, D);
                    a357_mulc(&t, 4, D);
                    a357_mulc(&t, 2, D);
                    a357_add(&A, sign, &t);
                    f = N / 4;
                    a357_init(&u);
                    a357_mulc(&u, m / 2, D);
                    a357_mulc(&u, 3 * m, D);
                    a357_fact(&u, f, D);
                    a357_pow(&u, 4, f, D);
                    a357_mulc(&u, 2, D);
                    a357_add(&A, sign, &u);
                } else {
                    uint64_t f = (N - 2) / 4;
                    a357_T t;
                    a357_init(&t);
                    a357_mulc(&t, m, D);
                    a357_mulc(&t, 2 * m, D);
                    a357_fact(&t, f, D);
                    a357_pow(&t, 4, f, D);
                    a357_mulc(&t, 2, D);
                    a357_mulc(&t, 2, D);
                    a357_add(&A, sign, &t);
                }
            } else {
                if (m % 2 == 1) {
                    a357_refl_big(&A, sign, d, N, m, phi, m, 1, D);
                } else {
                    a357_refl_big(&A, sign, d, N, m, phi, m / 2, 2, D);
                    a357_refl_big(&A, sign, d, N, m, phi, m / 2, 0, D);
                }
            }
        }
    }

    A.Qp += (seq_t)(A.Rp / D);
    A.Rp %= D;
    A.Qn += (seq_t)(A.Rn / D);
    A.Rn %= D;
    return A.Qp - A.Qn;
}
