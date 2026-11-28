/*
 * A322861  Lexicographically earliest such sequence a that a(i) = a(j) =>
 *          A278222(A285330(i)) = A278222(A285330(j)) for all i, j.
 * https://oeis.org/A322861
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of
 *            A278222(A285330(n)); computed by classifying the prime signature
 *            of A005940(A285330(k)+1) (sorted run lengths of 1-bits of
 *            A285330(k)) for k=1..n and numbering classes by first occurrence
 * Range:     u8 n <= 3237, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi.h"

#define A322861_KL 40

static void A322861_rec(size_t pos, uint64_t prod, const uint64_t *primes, size_t cnt,
                        uint64_t N, uint64_t *best)
{
    if (pos == cnt) {
        if (prod < N && prod > *best) *best = prod;
        return;
    }
    uint64_t p = primes[pos];
    uint64_t cur = prod;
    for (;;) {
        if (cur > (N - 1) / p) break;
        cur *= p;
        A322861_rec(pos + 1, cur, primes, cnt, N, best);
    }
}

static void A322861_sort_desc(int *v, int cnt)
{
    for (int i = 1; i < cnt; i++) {
        int x = v[i];
        int j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
}

/* key[0] = number of runs, key[1..] = run lengths of ones, descending */
static void A322861_key(idx_t k, int *key)
{
    key[0] = 0;
    if (k <= 1) return;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)k, primes, exps, &cnt);
    bool sqfree = true;
    for (size_t i = 0; i < cnt; ++i)
        if (exps[i] > 1) { sqfree = false; break; }
    int runs[70];
    int nr = 0;
    if (sqfree) {
        long long ix[64];
        for (size_t i = 0; i < cnt; ++i)
            ix[i] = (long long)prime_pi((idx_t)primes[i]);
        for (size_t i = 1; i < cnt; i++) {
            long long x = ix[i];
            long long j = (long long)i - 1;
            while (j >= 0 && ix[j] > x) { ix[j + 1] = ix[j]; j--; }
            ix[j + 1] = x;
        }
        size_t i = 0;
        while (i < cnt) {
            size_t j = i;
            while (j + 1 < cnt && ix[j + 1] == ix[j] + 1) j++;
            runs[nr++] = (int)(j - i + 1);
            i = j + 1;
        }
    } else {
        uint64_t best = 0;
        A322861_rec(0, 1, primes, cnt, (uint64_t)k, &best);
        if (best == 0) best = 1;
        uint64_t m = best;
        int run = 0;
        while (m > 0) {
            if (m & 1) run++;
            else { if (run) { runs[nr++] = run; run = 0; } }
            m >>= 1;
        }
        if (run) runs[nr++] = run;
    }
    A322861_sort_desc(runs, nr);
    key[0] = nr;
    for (int i = 0; i < nr; i++) key[1 + i] = runs[i];
}

static int *A322861_ids = NULL;
static idx_t A322861_have = 0, A322861_cap = 0;
static int *A322861_dk = NULL;
static size_t A322861_nd = 0, A322861_dcap = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)1;
    if (n > A322861_cap) {
        idx_t nc = n * 2 + 16;
        A322861_ids = (int *)realloc(A322861_ids, (size_t)nc * sizeof(int));
        A322861_cap = nc;
    }
    int key[A322861_KL];
    while (A322861_have < n) {
        idx_t k = A322861_have + 1;
        A322861_key(k, key);
        size_t f = 0;
        bool found = false;
        for (size_t d = 0; d < A322861_nd && !found; d++) {
            const int *dk = A322861_dk + d * A322861_KL;
            if (dk[0] != key[0]) continue;
            bool eq = true;
            for (int i = 1; i <= key[0]; i++)
                if (dk[i] != key[i]) { eq = false; break; }
            if (eq) { found = true; f = d; }
        }
        if (!found) {
            if (A322861_nd >= A322861_dcap) {
                A322861_dcap = A322861_dcap * 2 + 16;
                A322861_dk = (int *)realloc(A322861_dk, A322861_dcap * A322861_KL * sizeof(int));
            }
            int *dk = A322861_dk + A322861_nd * A322861_KL;
            for (int i = 0; i <= key[0]; i++) dk[i] = key[i];
            f = A322861_nd++;
        }
        A322861_ids[k - 1] = (int)f + 1;
        A322861_have = k;
    }
    return (seq_t)A322861_ids[n - 1];
}
