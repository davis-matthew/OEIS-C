/*
 * A301982  Expansion of Product_{k>=1} (1 + x^k)^A034448(k).
 * https://oeis.org/A301982
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Euler transform of A034448 with signs for distinct parts: * b(n)
 *            = Sum_{d|n} (-1)^(n/d+1) * d * A034448(d), * a(0) = 1, a(n) =
 *            (1/n) * Sum_{j=1..n} b(j) * a(n-j)
 * Range:     u8 n <= 8, u16 n <= 19, u32 n <= 46, u64 n <= 119, u128 n <= 316,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A301982_cache = 0;
static idx_t A301982_size = 0;
static int A301982_isbig = -1;

static int A301982_detect_big(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 200; i++) t *= 2;
    return t != 0;
}

static long long *A301982_make_b(size_t M)
{
    uint64_t *c = (uint64_t *)malloc(M * sizeof(uint64_t));
    char *comp = (char *)calloc(M, 1);
    long long *b = (long long *)calloc(M, sizeof(long long));
    size_t i, j, p;
    for (i = 0; i < M; i++) c[i] = 1;
    for (p = 2; p < M; p++) {
        if (comp[p]) continue;
        for (j = 2 * p; j < M; j += p) comp[j] = 1;
        uint64_t q = p;
        while (q < M) {
            for (j = (size_t)q; j < M; j += (size_t)q)
                if ((j / (size_t)q) % p != 0) c[j] *= (q + 1);
            if (q > (uint64_t)M / p) break;
            q *= p;
        }
    }
    for (i = 1; i < M; i++) {
        long long v = (long long)(i * c[i]);
        for (j = i; j < M; j += i) {
            if (((j / i) & 1) == 1) b[j] += v; else b[j] -= v;
        }
    }
    free(c); free(comp);
    return b;
}

static void A301982_extend(idx_t N)
{
    size_t M = (size_t)N + 1;
    size_t old = (size_t)A301982_size;
    size_t i, j;
    long long *b = A301982_make_b(M);
    seq_t *a = mem_new(seq_t, M);
    for (i = 0; i < old; i++) a[i] = A301982_cache[i];
    if (A301982_cache) mem_free(A301982_cache);
    A301982_cache = a;
    if (old == 0) { a[0] = 1; old = 1; }

    for (i = old; i < M; i++) {
        seq_t si = (seq_t)(uint64_t)i;
        if (A301982_isbig) {
            seq_t P = 0, Q = 0;
            for (j = 1; j <= i; j++) {
                long long v = b[j];
                if (v > 0) P += (seq_t)(uint64_t)v * a[i - j];
                else if (v < 0) Q += (seq_t)(uint64_t)(-v) * a[i - j];
            }
            a[i] = (P - Q) / si;
        } else {
            seq_t Qp = 0, Qn = 0;
            __int128 R = 0;
            for (j = 1; j <= i; j++) {
                long long v = b[j];
                if (v == 0) continue;
                seq_t x = a[i - j];
                seq_t qa = x / si;
                long long ra = (long long)(x % si);
                if (v > 0) {
                    Qp += (seq_t)(uint64_t)v * qa;
                    R += (__int128)v * ra;
                } else {
                    Qn += (seq_t)(uint64_t)(-v) * qa;
                    R -= (__int128)(-v) * ra;
                }
            }
            if (R >= 0) {
                unsigned long long rq = (unsigned long long)(R / (__int128)i);
                a[i] = (Qp + (seq_t)rq) - Qn;
            } else {
                unsigned long long rq = (unsigned long long)((-R) / (__int128)i);
                a[i] = Qp - (Qn + (seq_t)rq);
            }
        }
    }
    free(b);
    A301982_size = (idx_t)M;
}

seq_t a(idx_t n)
{
    if (A301982_isbig < 0) A301982_isbig = A301982_detect_big();
    if (n >= A301982_size) {
        idx_t N = n;
        if (N < 64) N = 64;
        A301982_extend(N);
    }
    return A301982_cache[n];
}
