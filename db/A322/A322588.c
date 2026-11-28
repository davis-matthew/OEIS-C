/*
 * A322588  Lexicographically earliest such sequence a that for all i, j, a(i)
 *          = a(j) => f(i) = f(j), where f(n) = 0 for odd primes, and f(n) =
 *          A291750(n) for any other number.
 * https://oeis.org/A322588
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = rank of f(n) among distinct values of f in order of first
 *            appearance (restricted growth sequence), f(n)=0 for odd primes,
 *            else A291750(n)
 * Range:     u8 n <= 25, u16 n <= 963, u32 n <= 17317, u64 n <= 18926,
 *            u128 n <= 17348, big n <= 8605
 * Validated: full, timeout, 8605 terms through n = 8605 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A322588_A003557(uint64_t n) {
    seq_t result = 1;
    uint64_t temp = n;
    for (uint64_t p = 2; p * p <= temp; p++) {
        uint64_t e = 0;
        while (temp % p == 0) { temp /= p; e++; }
        for (uint64_t i = 1; i < e; i++) result *= (seq_t)p;
    }
    return result;
}

static seq_t A322588_A048250(uint64_t m) {
    if (m == 1) return (seq_t)1;
    seq_t result = 1;
    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            result = result * ((seq_t)p + 1);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) result = result * ((seq_t)m + 1);
    return result;
}

static bool A322588_oddprime(uint64_t m) {
    if (m < 3 || m % 2 == 0) return false;
    for (uint64_t p = 3; p <= m / p; p += 2)
        if (m % p == 0) return false;
    return true;
}

static seq_t A322588_f(uint64_t m) {
    if (A322588_oddprime(m)) return (seq_t)0;
    seq_t x = A322588_A003557(m);
    seq_t y = A322588_A048250(m);
    seq_t s = x + y;
    return (s * s + 2 - x - 3 * y) / 2;
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    seq_t *list = mem_new(seq_t, (size_t)N + 1);
    size_t cnt = 0;
    seq_t res = 0;
    for (uint64_t m = 1; m <= N; m++) {
        seq_t v = A322588_f(m);
        size_t k;
        for (k = 0; k < cnt; k++)
            if (list[k] == v) break;
        if (k == cnt) list[cnt++] = v;
        if (m == N) res = (seq_t)(k + 1);
    }
    mem_free(list);
    return res;
}
