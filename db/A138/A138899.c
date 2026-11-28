/*
 * A138899  First term of the first run of at least n consecutive numbers in
 *          A136110.
 * https://oeis.org/A138899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = first term of the first run of at least n consecutive
 *            integers in A136110; computed by a streaming sliding-window
 *            generation of A136110 (a(k) = k-th survivor) with a segmented
 *            divisor-count sieve, scanning for runs
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 15, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A138899_MAXK 64
#define A138899_BLK (1u << 20)
#define A138899_PLIM 131072

static uint64_t A138899_best[A138899_MAXK + 1];
static bool A138899_inited = false;

static uint64_t *A138899_buf = NULL;
static size_t A138899_head = 0, A138899_len = 0, A138899_cap = 0;
static uint64_t A138899_next = 1;

static uint32_t *A138899_primes = NULL;
static size_t A138899_np = 0;

static uint64_t *A138899_rem = NULL;
static uint16_t *A138899_tau = NULL;
static uint64_t A138899_blo = 0;
static bool A138899_have_block = false;

static uint64_t A138899_runstart = 0, A138899_runlen = 0, A138899_last = 0;

static void A138899_init(void)
{
    A138899_inited = true;
    A138899_cap = 1 << 14;
    A138899_buf = (uint64_t *)malloc(A138899_cap * sizeof(uint64_t));
    if (!A138899_buf) abort();

    char *comp = (char *)calloc(A138899_PLIM + 1, 1);
    if (!comp) abort();
    A138899_primes = (uint32_t *)malloc(sizeof(uint32_t) * 13000);
    if (!A138899_primes) abort();
    for (uint32_t i = 2; i <= A138899_PLIM; i++) {
        if (!comp[i]) {
            A138899_primes[A138899_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= A138899_PLIM; j += i) comp[j] = 1;
        }
    }
    free(comp);

    A138899_rem = (uint64_t *)malloc(sizeof(uint64_t) * A138899_BLK);
    A138899_tau = (uint16_t *)malloc(sizeof(uint16_t) * A138899_BLK);
    if (!A138899_rem || !A138899_tau) abort();
}

static void A138899_make_block(uint64_t blo)
{
    A138899_blo = blo;
    A138899_have_block = true;
    uint64_t hi = blo + A138899_BLK; /* exclusive */
    for (uint32_t i = 0; i < A138899_BLK; i++) {
        A138899_rem[i] = blo + i;
        A138899_tau[i] = 1;
    }
    uint64_t lo = blo == 0 ? 1 : blo;
    for (size_t k = 0; k < A138899_np; k++) {
        uint64_t p = A138899_primes[k];
        if (p * p >= hi) break;
        uint64_t s = ((lo + p - 1) / p) * p;
        for (uint64_t m = s; m < hi; m += p) {
            uint64_t idx = m - blo;
            uint64_t r = A138899_rem[idx] / p;
            unsigned e = 1;
            while (r % p == 0) { r /= p; e++; }
            A138899_rem[idx] = r;
            A138899_tau[idx] = (uint16_t)(A138899_tau[idx] * (e + 1));
        }
    }
    for (uint32_t i = 0; i < A138899_BLK; i++) {
        if (A138899_rem[i] > 1) A138899_tau[i] = (uint16_t)(A138899_tau[i] * 2);
    }
}

static uint64_t A138899_tau_of(uint64_t v)
{
    if (!A138899_have_block || v < A138899_blo || v >= A138899_blo + A138899_BLK)
        A138899_make_block((v / A138899_BLK) * (uint64_t)A138899_BLK);
    return A138899_tau[v - A138899_blo];
}

static void A138899_append(void)
{
    if (A138899_len == A138899_cap) {
        if (A138899_head > 0) {
            memmove(A138899_buf, A138899_buf + A138899_head,
                    (A138899_len - A138899_head) * sizeof(uint64_t));
            A138899_len -= A138899_head;
            A138899_head = 0;
        } else {
            A138899_cap *= 2;
            A138899_buf = (uint64_t *)realloc(A138899_buf, A138899_cap * sizeof(uint64_t));
            if (!A138899_buf) abort();
        }
    }
    A138899_buf[A138899_len++] = A138899_next++;
}

static uint64_t A138899_step(void)
{
    while (A138899_len - A138899_head < 1) A138899_append();
    uint64_t v = A138899_buf[A138899_head];
    uint64_t t = A138899_tau_of(v);
    while (A138899_len - A138899_head <= t) A138899_append();
    size_t idx = A138899_head + (size_t)t;
    memmove(A138899_buf + idx, A138899_buf + idx + 1,
            (A138899_len - idx - 1) * sizeof(uint64_t));
    A138899_len--;
    A138899_head++;
    return v;
}

seq_t a(idx_t n)
{
    if (!A138899_inited) A138899_init();
    if (n == 0 || n > A138899_MAXK) return 0;
    while (A138899_best[n] == 0) {
        uint64_t v = A138899_step();
        if (A138899_runlen > 0 && v == A138899_last + 1) {
            A138899_runlen++;
        } else {
            A138899_runstart = v;
            A138899_runlen = 1;
        }
        A138899_last = v;
        if (A138899_runlen <= A138899_MAXK && A138899_best[A138899_runlen] == 0)
            A138899_best[A138899_runlen] = A138899_runstart;
    }
    return (seq_t)A138899_best[n];
}
