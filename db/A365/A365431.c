/*
 * A365431  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A364502(i) = A364502(j) for all i, j >= 1, where A364502(n) is
 *          the denominator of n / A005940(n).
 * https://oeis.org/A365431
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of A364502(n) =
 *            A005940(n)/gcd(n,A005940(n)); computed by sieving
 *            first-occurrence ranks of the injective key A365432 for k=1..n
 * Range:     u8 n <= 716, u16 n <= 43902, u32 n <= 43718, u64 n <= 44113,
 *            u128 n <= 43769, big n <= 44359
 * Validated: full, timeout, 44359 terms through n = 44359 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static void A365431_primes(uint64_t *pr, int cnt) {
    int c = 0;
    uint64_t x = 2;
    while (c < cnt) {
        int ok = 1;
        for (int j = 0; j < c; j++) {
            if (pr[j] * pr[j] > x) break;
            if (x % pr[j] == 0) { ok = 0; break; }
        }
        if (ok) pr[c++] = x;
        x++;
    }
}

static uint64_t A365431_key(uint64_t k, const uint64_t *pr) {
    enum { NP = 66 };
    uint64_t e[NP];
    for (int i = 0; i < NP; i++) e[i] = 0;
    uint64_t m = k - 1;
    int i = 0;
    while (m > 0) {
        if (m & 1) { e[i]++; m >>= 1; }
        else { m >>= 1; i++; }
    }
    int K = -1;
    for (int j = 0; j < NP; j++) {
        if (e[j] == 0) continue;
        uint64_t t = k, c = 0;
        while (t % pr[j] == 0) { t /= pr[j]; c++; }
        uint64_t r = c < e[j] ? c : e[j];
        e[j] -= r;
        if (e[j] > 0) K = j;
    }
    if (K < 0) return 0;
    unsigned char bits[160];
    int L = 0;
    for (int j = 0; j <= K; j++) {
        for (uint64_t q = 0; q < e[j]; q++) bits[L++] = 1;
        if (j < K) bits[L++] = 0;
    }
    uint64_t res = 0;
    for (int p = L - 1; p >= 0; p--) res = res * 2 + bits[p];
    return res;
}

seq_t a(idx_t n) {
    uint64_t pr[66];
    A365431_primes(pr, 66);
    size_t sz = (size_t)(2 * n + 4);
    uint32_t *first = (uint32_t *)calloc(sz, sizeof(uint32_t));
    uint32_t cnt = 0, ans = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        uint64_t key = A365431_key(k, pr);
        if (first[key] == 0) first[key] = ++cnt;
        if (k == (uint64_t)n) ans = first[key];
    }
    free(first);
    return (seq_t)ans;
}
