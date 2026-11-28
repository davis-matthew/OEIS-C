/*
 * A048748  Mean integral divisors associated with A048747.
 * https://oeis.org/A048748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = sigma(b(n))/tau(b(n)), where b = A048747 is found by a
 *            search: scan composites k, keep those whose sigma(k)/tau(k) is
 *            an integer not seen before
 * Range:     u8 n <= 22, u16 n <= 3122, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A048748_means = NULL;
static size_t A048748_len = 0;
static size_t A048748_cap = 0;
static uint64_t A048748_next = 4;

static void A048748_sigma_tau(uint64_t m, seq_t *sg, seq_t *tu)
{
    seq_t s = 1, d = 1;
    uint64_t p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t term = 1, pw = 1;
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                term += pw;
                e++;
            }
            s *= term;
            d *= (seq_t)(e + 1);
        }
    }
    if (m > 1) {
        s *= ((seq_t)m + 1);
        d *= 2;
    }
    *sg = s;
    *tu = d;
}

seq_t a(idx_t n)
{
    while ((idx_t)A048748_len < n) {
        seq_t s, d;
        A048748_sigma_tau(A048748_next, &s, &d);
        if (d > 2 && s % d == 0) {
            seq_t mean = s / d;
            bool seen = false;
            size_t i;
            for (i = 0; i < A048748_len; ++i) {
                if (A048748_means[i] == mean) {
                    seen = true;
                    break;
                }
            }
            if (!seen) {
                if (A048748_len >= A048748_cap) {
                    size_t nc = A048748_cap ? A048748_cap * 2 : 64;
                    seq_t *tmp = mem_resize(seq_t, A048748_means, nc);
                    if (!tmp) exit(EXIT_FAILURE);
                    A048748_means = tmp;
                    A048748_cap = nc;
                }
                A048748_means[A048748_len++] = mean;
            }
        }
        ++A048748_next;
    }
    return A048748_means[(size_t)(n - 1)];
}
