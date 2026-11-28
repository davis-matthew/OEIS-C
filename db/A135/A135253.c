/*
 * A135253  Primes in A135485.
 * https://oeis.org/A135253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among A135485(k) = Sum_{i=1..k}
 *            prime(i)^(i-1); the code searches k = 1, 2, ...: each sum is
 *            screened by its residues mod the small primes (updated as k
 *            grows), then tested with Miller-Rabin
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 2, u128 n <= 2,
 *            big any n
 * Validated: full, pass, 4 terms through n = 4 (2026-11-26)
 * Helpers:   ipow_idx, ipow_u64_to_u64, is_prime_seq, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/ipow_idx.h"
#include "../utils/ipow_u64_to_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/is_prime_seq.h"

#define A135253_SIEVE 200000u
#define A135253_QLIM  20000u
#define A135253_MAXI  4000u

static uint32_t *A135253_pr = NULL;
static size_t A135253_npr = 0;
static size_t A135253_nq = 0;

static void A135253_init(void)
{
    if (A135253_pr) return;
    unsigned char *c = (unsigned char *)calloc(A135253_SIEVE + 1, 1);
    if (!c) abort();
    size_t cnt = 0;
    for (uint32_t i = 2; i <= A135253_SIEVE; ++i) {
        if (!c[i]) {
            ++cnt;
            for (uint64_t j = (uint64_t)i * i; j <= A135253_SIEVE; j += i) c[j] = 1;
        }
    }
    A135253_pr = (uint32_t *)malloc(cnt * sizeof(uint32_t));
    if (!A135253_pr) abort();
    size_t k = 0;
    for (uint32_t i = 2; i <= A135253_SIEVE; ++i) {
        if (!c[i]) {
            A135253_pr[k++] = i;
            if (i < A135253_QLIM) A135253_nq = k;
        }
    }
    A135253_npr = cnt;
    free(c);
}

static uint32_t A135253_pm32(uint32_t b, uint64_t e, uint32_t m)
{
    uint64_t r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = r * x % m;
        x = x * x % m;
        e >>= 1;
    }
    return (uint32_t)r;
}

static seq_t A135253_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = r * b % m;
        e >>= 1;
        if (e > 0) b = b * b % m;
    }
    return r;
}

static bool A135253_mr(seq_t N)
{
    seq_t d = N - 1;
    unsigned s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    static const unsigned bases[5] = {2, 3, 5, 7, 11};
    for (int k = 0; k < 5; ++k) {
        seq_t x = A135253_powmod((seq_t)bases[k], d, N);
        if (x == 1 || x == N - 1) continue;
        bool comp = true;
        for (unsigned r = 1; r < s; ++r) {
            x = x * x % N;
            if (x == N - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static bool A135253_is_bounded(void)
{
    seq_t t = 1;
    for (int k = 0; k < 200; ++k) t = t * 2;
    return t == 0;
}

static idx_t A135253_i = 0;
static seq_t *A135253_sum = NULL;
static uint64_t A135253_sum64 = 0;
static uint32_t *A135253_res = NULL;
static seq_t *A135253_found = NULL;
static size_t A135253_nfound = 0;
static size_t A135253_cap = 0;
static int A135253_bounded = -1;

static void A135253_step(void)
{
    idx_t i = ++A135253_i;
    uint32_t p = A135253_pr[i - 1];
    A135253_sum[0] += ipow_idx((seq_t)p, i - 1);
    if (i <= 12) A135253_sum64 += ipow_u64_to_u64(p, i - 1);
    bool has_factor = false;
    for (size_t j = 0; j < A135253_nq; ++j) {
        uint32_t q = A135253_pr[j];
        uint32_t t = A135253_pm32(p % q, (uint64_t)(i - 1), q);
        uint32_t r = A135253_res[j] + t;
        if (r >= q) r -= q;
        A135253_res[j] = r;
        if (r == 0) has_factor = true;
    }
    bool isp;
    if (i <= 12) {
        isp = is_prime_u64(A135253_sum64);
    } else if (has_factor) {
        isp = false;
    } else if (A135253_bounded) {
        isp = is_prime_seq(A135253_sum[0]);
    } else {
        isp = A135253_mr(A135253_sum[0]);
    }
    if (isp) {
        if (A135253_nfound == A135253_cap) {
            size_t nc = A135253_cap ? A135253_cap * 2 : 8;
            if (A135253_found == NULL) A135253_found = mem_new(seq_t, nc);
            else A135253_found = mem_resize(seq_t, A135253_found, nc);
            A135253_cap = nc;
        }
        A135253_found[A135253_nfound++] = A135253_sum[0];
    }
}

seq_t a(idx_t n)
{
    A135253_init();
    if (A135253_bounded < 0) A135253_bounded = A135253_is_bounded() ? 1 : 0;
    if (A135253_sum == NULL) {
        A135253_sum = mem_new(seq_t, 1);
        A135253_sum[0] = 0;
        A135253_res = (uint32_t *)calloc(A135253_nq, sizeof(uint32_t));
        if (!A135253_res) abort();
    }
    while ((idx_t)A135253_nfound < n && A135253_i < A135253_MAXI
           && (size_t)A135253_i < A135253_npr)
        A135253_step();
    if (n >= 1 && n <= (idx_t)A135253_nfound) return A135253_found[n - 1];
    return 0;
}
