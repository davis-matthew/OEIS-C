/*
 * A356455  Numbers m = A005940(n) such that A005940(n) < (n-1), listed in
 *          order of appearance in A005940.
 * https://oeis.org/A356455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005940(k) for the n-th k (k>=2) with A005940(k) < k-1,
 *            in increasing order of k; found by scanning with memoization
 * Range:     u8 n <= 42, u16 n <= 1769, u32 n <= 13175, u64 n <= 13175,
 *            u128 n <= 13175, big any n
 * Validated: full, pass, 13175 terms through n = 13175 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A356455_primes[64];
static int A356455_np = 0;

static void A356455_init(void) {
    if (A356455_np) return;
    uint64_t c = 2;
    while (A356455_np < 64) {
        int ok = 1;
        for (int j = 0; j < A356455_np; j++) {
            if (A356455_primes[j] * A356455_primes[j] > c) break;
            if (c % A356455_primes[j] == 0) { ok = 0; break; }
        }
        if (ok) A356455_primes[A356455_np++] = c;
        c++;
    }
}

/* m = index-1 in A005940; true if A005940 value < m */
static int A356455_is_term(uint64_t m) {
    uint64_t t = m, v = 1;
    int i = 1;
    while (t > 0) {
        if (t & 1) {
            uint64_t p = A356455_primes[i - 1];
            if (v > (m - 1) / p) return 0;
            v *= p;
            t = (t - 1) / 2;
        } else {
            t /= 2;
            i++;
        }
    }
    return v < m;
}

static seq_t A356455_value(uint64_t m) {
    uint64_t t = m;
    seq_t r = 1;
    int i = 1;
    while (t > 0) {
        if (t & 1) {
            r *= (seq_t)A356455_primes[i - 1];
            t = (t - 1) / 2;
        } else {
            t /= 2;
            i++;
        }
    }
    return r;
}

static uint64_t *A356455_ms = 0;
static size_t A356455_cnt = 0, A356455_cap = 0;
static uint64_t A356455_next = 1;

seq_t a(idx_t n) {
    A356455_init();
    while (A356455_cnt < (size_t)n) {
        uint64_t m = A356455_next++;
        if (A356455_is_term(m)) {
            if (A356455_cnt == A356455_cap) {
                A356455_cap = A356455_cap ? A356455_cap * 2 : 1024;
                A356455_ms = (uint64_t *)realloc(A356455_ms, A356455_cap * sizeof(uint64_t));
            }
            A356455_ms[A356455_cnt++] = m;
        }
    }
    return A356455_value(A356455_ms[n - 1]);
}
