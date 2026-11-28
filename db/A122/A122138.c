/*
 * A122138  Indices k such that A122136(k) is a prime.
 * https://oeis.org/A122138
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A122136(k) is prime, where A122136(k) =
 *            Numerator[ Sum_{i=1..k} prime(i)^2 / Product_{i=1..k} prime(i)
 *            ]; computed by a running scan over k with a primality test
 * Range:     u8 n <= 5, u16 n <= 15, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static uint64_t *A122138_pr = NULL;
static size_t A122138_np = 0, A122138_pcap = 0;
static idx_t *A122138_found = NULL;
static size_t A122138_nf = 0, A122138_fcap = 0;
static idx_t A122138_k = 0;
static seq_t A122138_sum = 0;

static uint64_t A122138_add_prime(void)
{
    uint64_t c;
    if (A122138_np == 0) c = 2;
    else if (A122138_np == 1) c = 3;
    else {
        c = A122138_pr[A122138_np - 1] + 2;
        for (;;) {
            bool ok = true;
            for (size_t i = 1; i < A122138_np; ++i) {
                uint64_t q = A122138_pr[i];
                if (q * q > c) break;
                if (c % q == 0) { ok = false; break; }
            }
            if (ok) break;
            c += 2;
        }
    }
    if (A122138_np == A122138_pcap) {
        A122138_pcap = A122138_pcap ? A122138_pcap * 2 : 64;
        A122138_pr = (uint64_t *)realloc(A122138_pr, A122138_pcap * sizeof(uint64_t));
    }
    A122138_pr[A122138_np++] = c;
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A122138_nf < (size_t)n) {
        uint64_t p = A122138_add_prime();
        A122138_k++;
        A122138_sum += (seq_t)p * (seq_t)p;
        seq_t g = 1;
        for (size_t i = 0; i < A122138_np; ++i) {
            seq_t q = (seq_t)A122138_pr[i];
            if (A122138_sum % q == 0) g *= q;
        }
        seq_t v = A122138_sum / g;
        if (is_prime_seq(v)) {
            if (A122138_nf == A122138_fcap) {
                A122138_fcap = A122138_fcap ? A122138_fcap * 2 : 64;
                A122138_found = (idx_t *)realloc(A122138_found, A122138_fcap * sizeof(idx_t));
            }
            A122138_found[A122138_nf++] = A122138_k;
        }
    }
    return (seq_t)A122138_found[n - 1];
}
