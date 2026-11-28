/*
 * A361419  Numbers k such that there is a unique number m for which the sum
 *          of the aliquot infinitary divisors of m (A126168) is k.
 * https://oeis.org/A361419
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Write m as a product of distinct "Fermi-Dirac primes" q
 *            = p^(2^j). Then A126168(m) = Prod(q+1) - Prod(q). For each k,
 *            count the sets of q that give k (one q: k = 1; two q: k =
 *            q1+q2+1; three or more: enumerated by DFS with pruning). Keep k
 *            when the count is exactly 1 (k = 0 comes only fro...
 * Range:     u8 n <= 38, u16 n <= 8696, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint64_t u64_a361419;

static u64_a361419 A361419_K;
static uint8_t *A361419_isq;     /* 1 if q = p^(2^b) for a prime p */
static uint8_t *A361419_cnt3;
static u64_a361419 *A361419_comp;
static size_t A361419_ncomp;
static u64_a361419 *A361419_terms;
static size_t A361419_nterms = 0;
static u64_a361419 A361419_done = 0;

static void A361419_dfs(int c, size_t last, u64_a361419 R, u64_a361419 S, u64_a361419 P)
{
    for (size_t i = last + 1; i < A361419_ncomp; i++) {
        u64_a361419 q = A361419_comp[i];
        if (c == 1) { if (q * q > A361419_K) break; }
        else { if (R * q > A361419_K) break; }
        u64_a361419 R2 = (c == 1) ? q : R * q;
        u64_a361419 P2 = P * q;
        u64_a361419 S2 = S * (q + 1);
        if (c + 1 >= 3) {
            u64_a361419 s = S2 - P2;
            if (s <= A361419_K && A361419_cnt3[s] < 255) A361419_cnt3[s]++;
        }
        A361419_dfs(c + 1, i, R2, S2, P2);
    }
}

static int A361419_two(u64_a361419 k)
{
    u64_a361419 t = k - 1;
    int c = 0;
    if (t & 1) {
        /* one of the two is a power of 2 of the form 2^(2^j), the other is odd */
        u64_a361419 w = 2;
        while (w < t) {
            u64_a361419 o = t - w;
            if (o <= A361419_K && A361419_isq[o]) { if (++c >= 2) break; }
            if (w > 65536) break;
            w = w * w;
        }
    } else {
        for (size_t i = 0; i < A361419_ncomp; i++) {
            u64_a361419 q1 = A361419_comp[i];
            if (q1 * 2 >= t) break;
            u64_a361419 q2 = t - q1;
            if (A361419_isq[q2]) { if (++c >= 2) break; }
        }
    }
    return c;
}

static void A361419_build(u64_a361419 K)
{
    free(A361419_isq); free(A361419_cnt3); free(A361419_comp); free(A361419_terms);
    A361419_K = K;
    A361419_isq = (uint8_t *)calloc(K + 2, 1);
    A361419_cnt3 = (uint8_t *)calloc(K + 2, 1);
    uint8_t *comp = (uint8_t *)calloc(K + 2, 1);
    A361419_terms = (u64_a361419 *)malloc((K + 2) * sizeof(u64_a361419));
    for (u64_a361419 i = 2; i <= K; i++) {
        if (comp[i]) continue;
        for (u64_a361419 j = i * i; j <= K; j += i) comp[j] = 1;
        u64_a361419 q = i;
        while (q <= K) {
            A361419_isq[q] = 1;
            if (q > 0xFFFFFFFFULL) break;
            q = q * q;
        }
    }
    free(comp);
    size_t cnt = 0;
    for (u64_a361419 q = 2; q <= K; q++) if (A361419_isq[q]) cnt++;
    A361419_comp = (u64_a361419 *)malloc((cnt + 1) * sizeof(u64_a361419));
    A361419_ncomp = 0;
    for (u64_a361419 q = 2; q <= K; q++) if (A361419_isq[q]) A361419_comp[A361419_ncomp++] = q;
    for (size_t i = 0; i < A361419_ncomp; i++) {
        u64_a361419 q = A361419_comp[i];
        if (q * q > K) break;
        A361419_dfs(1, i, 1, q + 1, q);
    }
    A361419_nterms = 0;
    A361419_terms[A361419_nterms++] = 0;
    for (u64_a361419 k = 2; k <= K; k++) {
        int tot = A361419_cnt3[k];
        if (tot < 2) tot += A361419_two(k);
        if (tot == 1) A361419_terms[A361419_nterms++] = k;
    }
    A361419_done = K;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A361419_done == 0) A361419_build(4096);
    while (A361419_nterms < (size_t)n) A361419_build(A361419_done * 2);
    return (seq_t)A361419_terms[n - 1];
}
