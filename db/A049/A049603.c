/*
 * A049603  (1+e)-sigma perfect numbers: (1+e) - sigma(x) = 2*x.
 * https://oeis.org/A049603
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   search -- DFS over factorizations x = prod p^e with prod
 *            (1+sum_{d|e} p^d) = 2*x, i.e. A051378(x) = 2x
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/is_prime_u64.h"

#define A049603_LIM 320000000000ULL

static uint64_t A049603_res[64];
static int A049603_cnt = 0;
static bool A049603_done = false;
static uint32_t *A049603_pr = NULL;
static size_t A049603_np = 0;

static void A049603_add(uint64_t x) {
    if (A049603_cnt >= 64) return;
    for (int i = 0; i < A049603_cnt; ++i) if (A049603_res[i] == x) return;
    int j = A049603_cnt++;
    while (j > 0 && A049603_res[j - 1] > x) { A049603_res[j] = A049603_res[j - 1]; --j; }
    A049603_res[j] = x;
}

static void A049603_dfs(uint64_t m, uint64_t s, size_t start, uint64_t lastp) {
    const uint64_t L = A049603_LIM;
    if (2 * m > s) {
        uint64_t d = 2 * m - s;
        if (s % d == 0) {
            uint64_t p = s / d;
            if (p > lastp && p <= L / m && is_prime_u64(p)) A049603_add(m * p);
        }
    }
    double lr = log((double)s / (double)m);
    double budget = log((double)(L / m));
    for (size_t i = start; i < A049603_np; ++i) {
        uint64_t p = A049603_pr[i];
        if (p > L / m / p) break;
        double lp = log((double)p);
        double k = floor(budget / lp + 1e-9);
        double g = 1.0 + 1.0 / (double)p + 1.0 / ((double)p * (double)p);
        if (lr + k * log(g) < 0.693147180559945 - 1e-9) break;
        uint64_t pe = p;
        for (int e = 1; pe <= L / m; ++e) {
            uint64_t f = 1;
            uint64_t q = 1;
            for (int d = 1; d <= e; ++d) {
                q *= p;
                if (e % d == 0) f += q;
            }
            uint64_t m2 = m * pe, s2 = s * f;
            if (s2 == 2 * m2) {
                if (e >= 2) A049603_add(m2);
            } else if (s2 < 2 * m2) {
                A049603_dfs(m2, s2, i + 1, p);
            }
            if (pe > L / m / p) break;
            pe *= p;
        }
    }
}

static void A049603_init(void) {
    const uint32_t N = 600000;
    unsigned char *sv = (unsigned char *)calloc(N + 1, 1);
    A049603_pr = (uint32_t *)malloc(sizeof(uint32_t) * 50000);
    for (uint32_t i = 2; i <= N; ++i) {
        if (!sv[i]) {
            A049603_pr[A049603_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= N; j += i) sv[j] = 1;
        }
    }
    free(sv);
    A049603_dfs(1, 1, 0, 1);
    A049603_done = true;
}

seq_t a(idx_t n) {
    if (!A049603_done) A049603_init();
    if (n == 0 || n > (idx_t)A049603_cnt) return 0;
    return (seq_t)A049603_res[n - 1];
}
