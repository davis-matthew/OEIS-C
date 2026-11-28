/*
 * A286243  Filter-sequence: a(n) = A278222(A064216(n)).
 * https://oeis.org/A286243
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A278222(A064216(n)); A064216(n) = A064989(2n-1) replaces
 *            each p^e in 2n-1 by prevprime(p)^e; A278222(m) = least number
 *            with the same prime signature as A005940(m+1)
 * Range:     u8 n <= 89, u16 n <= 1701, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static const unsigned A278222_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,
    73,79,83,89,97,101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,
    179,181,191,193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,
    283,293,307,311
};

static seq_t A278222_a(uint64_t n)
{
    int e[72];
    int i, j, k, cnt = 0;
    for (i = 0; i < 72; i++) e[i] = 0;
    uint64_t m = n;
    int idx = 0;
    while (m > 0) {
        if (m & 1) {
            e[idx]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            idx++;
        }
    }
    int v[72];
    for (i = 0; i < 72; i++) if (e[i] > 0) v[cnt++] = e[i];
    for (i = 1; i < cnt; i++) {
        int x = v[i];
        j = i - 1;
        while (j >= 0 && v[j] < x) { v[j + 1] = v[j]; j--; }
        v[j + 1] = x;
    }
    seq_t result = 1;
    for (i = 0; i < cnt && i < 64; i++) {
        for (k = 0; k < v[i]; k++) result *= (seq_t)A278222_pr[i];
    }
    return result;
}

static int A064216_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x == 2) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A064216_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A064216_is_prime(q))
            return q;
    return 2;
}

static uint64_t A064216_a(uint64_t n)
{
    uint64_t t = 2ULL * n - 1ULL;
    if (t <= 1ULL)
        return 1;
    uint64_t temp = t;
    uint64_t result = 1;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            int ex = 0;
            while (temp % p == 0) {
                temp /= p;
                ex++;
            }
            uint64_t prev = A064216_prevprime(p);
            for (int i = 0; i < ex; ++i)
                result *= prev;
        }
    }
    if (temp > 1ULL)
        result *= A064216_prevprime(temp);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = A064216_a((uint64_t)n);
    return A278222_a(m);
}
