/*
 * A369164  a(n) = A001221(A000688(n)).
 * https://oeis.org/A369164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = omega(A000688(n)); A000688(n) = Product_{p^e || n}
 *            partitions(e), so a(n) = number of distinct primes dividing any
 *            partitions(e) over the exponents e in n's factorization
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A369164_part[65];
static int A369164_init = 0;

static void A369164_setup(void) {
    if (A369164_init) return;
    for (int i = 0; i < 65; i++) A369164_part[i] = 0;
    A369164_part[0] = 1;
    for (int k = 1; k < 65; k++)
        for (int i = k; i < 65; i++)
            A369164_part[i] += A369164_part[i - k];
    A369164_init = 1;
}

static int A369164_add(uint64_t *list, int cnt, uint64_t p) {
    for (int i = 0; i < cnt; i++)
        if (list[i] == p) return cnt;
    list[cnt] = p;
    return cnt + 1;
}

seq_t a(idx_t n) {
    A369164_setup();
    uint64_t primes[512];
    int cnt = 0;
    uint64_t t = (uint64_t)n;
    int seen_exp[65];
    for (int i = 0; i < 65; i++) seen_exp[i] = 0;

    for (uint64_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            int e = 0;
            while (t % p == 0) { t /= p; e++; }
            if (e < 65) seen_exp[e] = 1;
        }
    }
    /* leftover t > 1 is prime with exponent 1: partitions(1)=1, no primes */

    for (int e = 2; e < 65; e++) {
        if (!seen_exp[e]) continue;
        uint64_t v = A369164_part[e];
        for (uint64_t q = 2; q <= v / q; q++) {
            if (v % q == 0) {
                while (v % q == 0) v /= q;
                cnt = A369164_add(primes, cnt, q);
            }
        }
        if (v > 1) cnt = A369164_add(primes, cnt, v);
    }
    return (seq_t)cnt;
}
