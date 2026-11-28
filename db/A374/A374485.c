/*
 * A374485  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A350388(i) = A350388(j) and A351569(i) = A351569(j), for all i,
 *          j >= 1.
 * https://oeis.org/A374485
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A350388(n), A351569(n)]; computed by labelling pairs in order
 *            of first appearance (hash table)
 * Range:     u8 n <= 393, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A374485_labels = NULL;
static uint64_t A374485_size = 0;

static void A374485_pair(uint64_t m, uint64_t *s, uint64_t *t)
{
    uint64_t S = 1, T = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t e = 0, pw = 1, sg = 1;
            while (m % p == 0) {
                m /= p;
                ++e;
                pw *= p;
                sg += pw;
            }
            if (e & 1ULL) T *= sg;
            else S *= pw;
        }
    }
    if (m > 1) T *= (m + 1);
    *s = S;
    *t = T;
}

static void A374485_build(uint64_t N)
{
    uint64_t cap = 16;
    while (cap < 2 * N) cap <<= 1;
    uint64_t *ks = (uint64_t *)calloc((size_t)cap, sizeof(uint64_t));
    uint64_t *kt = (uint64_t *)calloc((size_t)cap, sizeof(uint64_t));
    uint32_t *kl = (uint32_t *)calloc((size_t)cap, sizeof(uint32_t));
    uint32_t *lab = (uint32_t *)calloc((size_t)(N + 1), sizeof(uint32_t));
    uint32_t next = 0;
    for (uint64_t m = 1; m <= N; ++m) {
        uint64_t s, t;
        A374485_pair(m, &s, &t);
        uint64_t h = s * 0x9E3779B97F4A7C15ULL ^ (t + 0x7F4A7C15ULL) * 0xC2B2AE3D27D4EB4FULL;
        h ^= h >> 29;
        uint64_t i = h & (cap - 1);
        while (kl[i] != 0 && !(ks[i] == s && kt[i] == t))
            i = (i + 1) & (cap - 1);
        if (kl[i] == 0) {
            ks[i] = s;
            kt[i] = t;
            kl[i] = ++next;
        }
        lab[m] = kl[i];
    }
    free(ks);
    free(kt);
    free(kl);
    free(A374485_labels);
    A374485_labels = lab;
    A374485_size = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A374485_size) {
        uint64_t N = (uint64_t)n;
        if (N < 2 * A374485_size) N = 2 * A374485_size;
        if (N < 1024) N = 1024;
        A374485_build(N);
    }
    return (seq_t)A374485_labels[n];
}
