/*
 * A175889  a(n) = the first term in A175888 ending with n.
 * https://oeis.org/A175889
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, hard, nonn
 * Formula:   a(n) = first term of A175888 ending in digit n (n=10 -> digit
 *            0); computed by a segmented sigma sieve scan of A175888 terms,
 *            sigma(k) < min(sigma(k-2),sigma(k-1),sigma(k+1),sigma(k+2))
 * Range:     u8 n <= 1, u16 n <= 1, u32 n <= 9, u64 n <= 9, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A175889_W 262144
#define A175889_LIMIT 30000000ULL

static uint64_t A175889_found[10];
static bool A175889_have[10];
static uint64_t A175889_next = 3;
static uint64_t A175889_sig[A175889_W + 8];
static uint64_t A175889_rem[A175889_W + 8];
static uint32_t A175889_pr[1000];
static int A175889_npr = 0;

static void A175889_init_primes(void)
{
    if (A175889_npr) return;
    bool comp[5200];
    for (int i = 0; i < 5200; i++) comp[i] = false;
    for (int i = 2; i < 5200; i++) {
        if (!comp[i]) {
            if (A175889_npr < 1000) A175889_pr[A175889_npr++] = (uint32_t)i;
            for (int j = i * i; j < 5200; j += i) comp[j] = true;
        }
    }
}

static void A175889_scan_segment(void)
{
    uint64_t base = A175889_next;
    uint64_t start = base - 2;
    size_t len = (size_t)A175889_W + 4;
    for (size_t i = 0; i < len; i++) {
        A175889_rem[i] = start + i;
        A175889_sig[i] = 1;
    }
    uint64_t end = start + len;
    for (int k = 0; k < A175889_npr; k++) {
        uint64_t p = A175889_pr[k];
        if (p * p >= end) break;
        uint64_t first = ((start + p - 1) / p) * p;
        for (uint64_t m = first; m < end; m += p) {
            size_t i = (size_t)(m - start);
            uint64_t r = A175889_rem[i];
            uint64_t term = 1, pw = 1;
            while (r % p == 0) {
                r /= p;
                pw *= p;
                term += pw;
            }
            A175889_rem[i] = r;
            A175889_sig[i] *= term;
        }
    }
    for (size_t i = 0; i < len; i++) {
        if (A175889_rem[i] > 1) A175889_sig[i] *= (A175889_rem[i] + 1);
    }
    for (size_t i = 2; i < (size_t)A175889_W + 2; i++) {
        uint64_t s = A175889_sig[i];
        if (s < A175889_sig[i - 2] && s < A175889_sig[i - 1] &&
            s < A175889_sig[i + 1] && s < A175889_sig[i + 2]) {
            uint64_t m = start + i;
            int d = (int)(m % 10);
            if (!A175889_have[d]) {
                A175889_have[d] = true;
                A175889_found[d] = m;
            }
        }
    }
    A175889_next = base + A175889_W;
}

seq_t a(idx_t n)
{
    if (n < 1 || n > 10) return (seq_t)0;
    int d = (int)(n % 10);
    A175889_init_primes();
    while (!A175889_have[d] && A175889_next <= A175889_LIMIT)
        A175889_scan_segment();
    if (!A175889_have[d]) return (seq_t)0;
    return (seq_t)A175889_found[d];
}
