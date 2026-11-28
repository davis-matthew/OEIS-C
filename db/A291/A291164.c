/*
 * A291164  Numbers k such that 2^psi(k) == -1 (mod k) where psi(k) =
 *          A001615(k).
 * https://oeis.org/A291164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with 2^psi(k) == -1 (mod k), psi = A001615; by
 *            segmented sieve search (all prime factors of k must be 1 mod 4)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A291164_B 65536

static uint64_t A291164_terms[4096];
static int A291164_nterms = 0;
static uint64_t A291164_next = 5;
static uint32_t A291164_primes[7000];
static int A291164_np = 0;

static uint64_t A291164_rem[A291164_B];
static uint64_t A291164_psi[A291164_B];
static unsigned char A291164_bad[A291164_B];

static void A291164_init(void) {
    if (A291164_np) return;
    static unsigned char comp[70000];
    for (uint32_t i = 2; i < 70000; i++) {
        if (!comp[i]) {
            if (A291164_np < 7000) A291164_primes[A291164_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j < 70000; j += i) comp[j] = 1;
        }
    }
    A291164_terms[A291164_nterms++] = 1;
}

static uint64_t A291164_powmod2(uint64_t e, uint64_t m) {
    uint64_t r = 1, b = 2 % m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n) {
    A291164_init();
    while ((idx_t)A291164_nterms < n) {
        uint64_t lo = A291164_next, hi = lo + A291164_B;
        for (uint64_t i = 0; i < A291164_B; i++) {
            A291164_rem[i] = lo + i;
            A291164_psi[i] = lo + i;
            A291164_bad[i] = 0;
        }
        for (int pi = 0; pi < A291164_np; pi++) {
            uint64_t p = A291164_primes[pi];
            if (p * p >= hi) break;
            uint64_t start = ((lo + p - 1) / p) * p;
            if ((p & 3) != 1) {
                for (uint64_t m = start; m < hi; m += p) A291164_bad[m - lo] = 1;
            } else {
                for (uint64_t m = start; m < hi; m += p) {
                    uint64_t idx = m - lo;
                    A291164_rem[idx] /= p;
                    A291164_psi[idx] = A291164_psi[idx] / p * (p + 1);
                    while (A291164_rem[idx] % p == 0) A291164_rem[idx] /= p;
                }
            }
        }
        for (uint64_t i = 0; i < A291164_B; i++) {
            if (A291164_bad[i]) continue;
            uint64_t k = lo + i;
            uint64_t r = A291164_rem[i], ps = A291164_psi[i];
            if (r > 1) {
                if ((r & 3) != 1) continue;
                ps = ps / r * (r + 1);
            }
            if (A291164_powmod2(ps, k) == k - 1) {
                if (A291164_nterms < 4096) A291164_terms[A291164_nterms++] = k;
            }
        }
        A291164_next = hi;
    }
    return (seq_t)A291164_terms[n - 1];
}
