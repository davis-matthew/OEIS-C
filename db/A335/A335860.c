/*
 * A335860  Partial sums of A064097.
 * https://oeis.org/A335860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A053044(n) + A335429(n) = A064097(n!); A053044(n) is the
 *            number of totient iterations from n! to reach 1, computed on
 *            prime exponent vectors. A335429(n) = Sum_{k=1..n} A329697(k),
 *            computed by a DP over a largest-prime-factor sieve
 * Range:     u8 n <= 47, u16 n <= 4540, u32 n <= 8889, u64 n <= 8940,
 *            u128 n <= 8769, big n <= 8957
 * Validated: full, timeout, 8957 terms through n = 8957 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#define P1_MAX_N        10000
#define P1_MAX_PRIMES   2000
#define P1_MAX_FACTORS  10

typedef struct { int prime_idx; int exp; } P1_Factor;

static bool P1_initialized = false;
static int P1_primes[P1_MAX_PRIMES];
static int P1_prime_count;
static int P1_spf[P1_MAX_N + 1];
static int P1_prime_index_of[P1_MAX_N + 1];
static P1_Factor P1_factor_list[P1_MAX_N + 1][P1_MAX_FACTORS];
static int P1_factor_len[P1_MAX_N + 1];

static void P1_init(void)
{
    int i, j;
    for (i = 0; i <= P1_MAX_N; ++i) P1_spf[i] = i;
    for (i = 2; i * i <= P1_MAX_N; ++i) {
        if (P1_spf[i] == i) {
            for (j = i * i; j <= P1_MAX_N; j += i)
                if (P1_spf[j] == j) P1_spf[j] = i;
        }
    }
    P1_prime_count = 0;
    for (i = 0; i <= P1_MAX_N; ++i) P1_prime_index_of[i] = -1;
    for (i = 2; i <= P1_MAX_N; ++i) {
        if (P1_spf[i] == i) {
            P1_primes[P1_prime_count] = i;
            P1_prime_index_of[i] = P1_prime_count;
            ++P1_prime_count;
        }
    }
    for (i = 0; i <= P1_MAX_N; ++i) P1_factor_len[i] = 0;
    for (i = 2; i <= P1_MAX_N; ++i) {
        int x = i;
        while (x > 1) {
            int p = P1_spf[x];
            int e = 0;
            while (x % p == 0) { x /= p; ++e; }
            int idx = P1_prime_index_of[p];
            int fj = P1_factor_len[i];
            P1_factor_list[i][fj].prime_idx = idx;
            P1_factor_list[i][fj].exp       = e;
            ++P1_factor_len[i];
        }
    }
    P1_initialized = true;
}

static uint64_t A053044_a(uint64_t n)
{
    if (!P1_initialized) P1_init();
    if (n <= 1) return 0;

    static int cur[P1_MAX_PRIMES];
    static int nxt[P1_MAX_PRIMES];
    int i;

    for (i = 0; i < P1_prime_count; ++i) cur[i] = 0;

    for (i = 0; i < P1_prime_count; ++i) {
        int p = P1_primes[i];
        if (p > (int)n) break;
        int e = 0;
        int power = p;
        while (power <= (int)n) {
            e += (int)(n / power);
            if (power > (int)(n / p)) break;
            power *= p;
        }
        cur[i] = e;
    }

    int steps = 0;
    for (;;) {
        bool all_zero = true;
        for (i = 0; i < P1_prime_count; ++i)
            if (cur[i]) { all_zero = false; break; }
        if (all_zero) break;

        for (i = 0; i < P1_prime_count; ++i) nxt[i] = 0;

        for (i = 0; i < P1_prime_count; ++i) {
            int e = cur[i];
            if (!e) continue;
            if (e - 1 > 0) nxt[i] += e - 1;

            int p = P1_primes[i];
            int val = p - 1;
            int fl = P1_factor_len[val];
            for (int f = 0; f < fl; ++f) {
                int idx = P1_factor_list[val][f].prime_idx;
                int expv = P1_factor_list[val][f].exp;
                nxt[idx] += expv;
            }
        }

        for (i = 0; i < P1_prime_count; ++i) cur[i] = nxt[i];
        ++steps;
    }
    return (uint64_t)steps;
}

static uint32_t *g_f = 0;
static uint64_t *g_ps = 0;
static uint64_t g_cap = 0;

static void A335429_build(uint64_t N)
{
    uint64_t p, m, k;
    uint32_t *lpf;
    if (g_f) { free(g_f); free(g_ps); }
    g_f = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    g_ps = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    lpf = (uint32_t *)calloc(N + 1, sizeof(uint32_t));
    for (p = 2; p <= N; p++) {
        if (lpf[p] == 0) {
            for (m = p; m <= N; m += p) lpf[m] = (uint32_t)p;
        }
    }
    g_f[0] = 0;
    g_ps[0] = 0;
    for (k = 1; k <= N; k++) {
        if ((k & (k - 1)) == 0) g_f[k] = 0;
        else g_f[k] = 1 + g_f[k - k / lpf[k]];
        g_ps[k] = g_ps[k - 1] + g_f[k];
    }
    free(lpf);
    g_cap = N;
}

static uint64_t A335429_a(uint64_t N)
{
    if (N > g_cap) {
        uint64_t c = g_cap * 2;
        if (c < 1024) c = 1024;
        if (c < N) c = N;
        A335429_build(c);
    }
    return g_ps[N];
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    return (seq_t)A053044_a(N) + (seq_t)A335429_a(N);
}
