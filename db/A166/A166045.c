/*
 * A166045  Positions of records in A165601.
 * https://oeis.org/A166045
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = positions of records in A165601, found by a sieve.
 *            A165601(k) = Sum_{i=0..2k+1} J(i,4k+3). Write m = 4k+3 = c*f^2
 *            with c squarefree, so D = -c is a fundamental discriminant. Then
 *            A165601(k) = (2 - J(2,m)) * h(D) * Prod_{p | f} (1 - (D/p)),
 *            where h(D) is the class number, and the value is P...
 * Range:     u8 n <= 13, u16 n <= 88, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: full, pass, 121 terms through n = 120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* SHARED_HELPER: Jacobi symbol (a|n) for odd positive n */
static int A166045_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static uint64_t *A166045_rec = 0;
static size_t A166045_nrec = 0;
static uint64_t A166045_lim = 0;

static void A166045_build(uint64_t N)
{
    int64_t X = (int64_t)(4 * N + 3);
    uint32_t *cnt = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
    uint32_t *core = (uint32_t *)malloc(((size_t)N + 1) * sizeof(uint32_t));
    uint32_t *prod = (uint32_t *)malloc(((size_t)N + 1) * sizeof(uint32_t));

    /* count reduced forms (a,b,c), b odd, |b|<=a<=c, b>=0 if |b|==a or a==c */
    for (int64_t a = 1; 3 * a * a <= X; a++) {
        for (int64_t b = -a + 1; b <= a; b++) {
            if ((b & 1) == 0) continue;
            int64_t c = (b < 0) ? a + 1 : a;
            for (;; c++) {
                int64_t d = 4 * a * c - b * b;
                if (d > X) break;
                cnt[(d - 3) / 4]++;
            }
        }
    }

    for (uint64_t n = 0; n <= N; n++) { core[n] = (uint32_t)(4 * n + 3); prod[n] = 1; }

    /* odd primes p with p^2 <= X */
    int64_t sq = 1;
    while ((sq + 1) * (sq + 1) <= X) sq++;
    char *comp = (char *)calloc((size_t)sq + 2, 1);
    for (int64_t p = 2; p <= sq; p++) {
        if (comp[p]) continue;
        for (int64_t j = p * p; j <= sq; j += p) comp[j] = 1;
        if (p == 2) continue;
        int64_t q = p * p;
        for (int64_t m = 3 * q; m <= X; m += 4 * q) {
            uint64_t n = (uint64_t)((m - 3) / 4);
            while (core[n] % (uint32_t)q == 0) core[n] /= (uint32_t)q;
        }
    }
    for (int64_t p = 3; p <= sq; p++) {
        if (comp[p]) continue;
        int64_t q = p * p;
        for (int64_t m = 3 * q; m <= X; m += 4 * q) {
            uint64_t n = (uint64_t)((m - 3) / 4);
            uint64_t r = core[n] % (uint64_t)p;
            if (r == 0) continue;
            int leg = A166045_jacobi((uint64_t)p - r, (uint64_t)p);
            if (leg == 1) prod[n] = 0;
            else prod[n] *= 2;
        }
    }
    free(comp);

    free(A166045_rec);
    A166045_rec = 0;
    A166045_nrec = 0;
    size_t cap = 0;
    bool started = false;
    int64_t best = 0;
    for (uint64_t n = 0; n <= N; n++) {
        uint64_t m = 4 * n + 3;
        uint64_t cc = core[n];
        int64_t v;
        if (cc == 3) v = (int64_t)prod[n];
        else {
            int64_t chi2 = ((m & 7) == 7) ? 1 : -1;
            v = (2 - chi2) * (int64_t)cnt[(cc - 3) / 4] * (int64_t)prod[n];
        }
        if (!started || v > best) {
            started = true;
            best = v;
            if (A166045_nrec == cap) {
                cap = cap ? cap * 2 : 256;
                A166045_rec = (uint64_t *)realloc(A166045_rec, cap * sizeof(uint64_t));
            }
            A166045_rec[A166045_nrec++] = n;
        }
    }
    free(cnt);
    free(core);
    free(prod);
    A166045_lim = N;
}

seq_t a(idx_t n)
{
    while (A166045_nrec <= (size_t)n) {
        uint64_t N = A166045_lim ? A166045_lim * 2 : 4096;
        A166045_build(N);
    }
    return (seq_t)A166045_rec[n];
}
