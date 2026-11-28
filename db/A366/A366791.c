/*
 * A366791  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A366388(j) = A366388(j) and A366788(i) = A366788(j), for all i,
 *          j >= 1.
 * https://oeis.org/A366791
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A366388(n), A366788(n)]; computed by a sieve for A366388,
 *            bit-gap formula for A366788, and first-occurrence hashing of
 *            pairs
 * Range:     u8 n <= 17422, u16 n <= 60431, u32 n <= 60047, u64 n <= 60995,
 *            u128 n <= 61782, big n <= 63126
 * Validated: full, timeout, 63126 terms through n = 63126 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned long long A366791_g(const unsigned long long *f, unsigned long long k)
{
    if (k == 1) return 0;
    return 1 + f[k];
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    unsigned long long N = (unsigned long long)n;
    unsigned long long L = N < 70 ? 70 : N;
    unsigned long long *spf = (unsigned long long*)malloc((L + 1) * sizeof(unsigned long long));
    unsigned long long *pidx = (unsigned long long*)calloc(L + 1, sizeof(unsigned long long));
    unsigned long long *f = (unsigned long long*)calloc(L + 1, sizeof(unsigned long long));
    if (!spf || !pidx || !f) { free(spf); free(pidx); free(f); return 0; }
    for (unsigned long long i = 0; i <= L; i++) spf[i] = i;
    for (unsigned long long i = 2; i * i <= L; i++)
        if (spf[i] == i)
            for (unsigned long long j = i * i; j <= L; j += i)
                if (spf[j] == j) spf[j] = i;
    unsigned long long cnt = 0;
    for (unsigned long long i = 2; i <= L; i++)
        if (spf[i] == i) pidx[i] = ++cnt;
    f[1] = 0;
    for (unsigned long long i = 2; i <= L; i++) {
        if ((i & 1ULL) == 0) f[i] = f[i >> 1];
        else if (spf[i] == i) f[i] = (i == 2) ? 0 : f[pidx[i]] + 1;
        else f[i] = f[spf[i]] + f[i / spf[i]];
    }

    unsigned long long cap = 1;
    while (cap < 2 * N + 2) cap <<= 1;
    uint64_t *keys = (uint64_t*)calloc(cap, sizeof(uint64_t));
    unsigned long long *vals = (unsigned long long*)calloc(cap, sizeof(unsigned long long));
    if (!keys || !vals) { free(spf); free(pidx); free(f); free(keys); free(vals); return 0; }

    unsigned long long next_id = 0, result = 0;
    for (unsigned long long m = 1; m <= N; m++) {
        unsigned long long exps[70];
        unsigned long long r = 0, prev = 0, bitpos = 1, tmp = m;
        while (tmp) {
            if (tmp & 1ULL) { exps[r++] = bitpos - prev - 1; prev = bitpos; }
            bitpos++;
            tmp >>= 1;
        }
        unsigned long long y = A366791_g(f, r);
        for (unsigned long long i = 0; i < r; i++)
            if (exps[i]) y += exps[i] * A366791_g(f, i + 1);
        unsigned long long x = f[m];
        uint64_t key = ((uint64_t)x << 32) ^ (uint64_t)y;
        uint64_t h = key * 0x9E3779B97F4A7C15ULL;
        unsigned long long pos = (unsigned long long)(h >> 20) & (cap - 1);
        unsigned long long id = 0;
        while (1) {
            if (vals[pos] == 0) {
                id = ++next_id;
                keys[pos] = key;
                vals[pos] = id;
                break;
            }
            if (keys[pos] == key) { id = vals[pos]; break; }
            pos = (pos + 1) & (cap - 1);
        }
        if (m == N) result = id;
    }
    free(spf); free(pidx); free(f); free(keys); free(vals);
    return (seq_t)result;
}
