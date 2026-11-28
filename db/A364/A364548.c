/*
 * A364548  Numbers k such that k divides A005941(k).
 * https://oeis.org/A364548
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest k such that k | A005941(k), where
 *            A005941(k) = 1 + Sum_{j=1..m} 2^(i_j - 1 + j - 1) for k =
 *            prime(i_1)*...*prime(i_m), i_1<=...<=i_m. Since A005941(2k) =
 *            2*A005941(k), terms are odd terms times powers of 2; odd terms
 *            found by a sieve search up to a fixed limit (divisibility c...
 * Range:     u8 n <= 12, u16 n <= 62, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A364548_LIM 3000000u

static uint32_t *A364548_spf = NULL;
static uint32_t *A364548_pi = NULL;
static uint64_t *A364548_odd = NULL;
static size_t A364548_cnt = 0;

static uint64_t A364548_powmod(uint64_t e, uint64_t mod) {
    uint64_t r = 1 % mod, b = 2 % mod;
    while (e) {
        if (e & 1) r = (r * b) % mod;
        b = (b * b) % mod;
        e >>= 1;
    }
    return r;
}

static void A364548_init(void) {
    if (A364548_odd) return;
    uint32_t L = A364548_LIM;
    A364548_spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A364548_pi = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A364548_odd = (uint64_t *)malloc(65536 * sizeof(uint64_t));
    uint32_t c = 0;
    for (uint32_t i = 2; i <= L; i++) {
        if (A364548_spf[i] == 0) {
            c++;
            for (uint64_t j = i; j <= L; j += i)
                if (A364548_spf[j] == 0) A364548_spf[j] = i;
        }
        A364548_pi[i] = c;
    }
    for (uint32_t o = 1; o <= L; o += 2) {
        uint64_t s = 0;
        uint32_t m = o;
        uint64_t j = 0;
        while (m > 1) {
            uint32_t p = A364548_spf[m];
            m /= p;
            s = (s + A364548_powmod((uint64_t)A364548_pi[p] - 1 + j, o)) % o;
            j++;
        }
        s = (s + 1) % o;
        if (s == 0 && A364548_cnt < 65536) A364548_odd[A364548_cnt++] = o;
    }
}

seq_t a(idx_t n) {
    A364548_init();
    size_t c = A364548_cnt;
    seq_t *cur = mem_new(seq_t, c);
    for (size_t i = 0; i < c; i++) cur[i] = (seq_t)A364548_odd[i];
    seq_t res = 1;
    for (idx_t t = 0; t < n; t++) {
        size_t best = 0;
        for (size_t i = 1; i < c; i++)
            if (cur[i] < cur[best]) best = i;
        res = cur[best];
        cur[best] = cur[best] * 2;
    }
    mem_free(cur);
    return res;
}
