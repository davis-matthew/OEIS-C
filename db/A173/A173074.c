/*
 * A173074  Numbers k such that A171715(k)=2*A173073(k).
 * https://oeis.org/A173074
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A171715(k) = 2*A173073(k); found by
 *            incremental search over k, tracking the k-th prime == 5 (mod 6)
 *            (2 first), the k-th prime == 1 (mod 6) (3 first), and the k-th
 *            nonprime (0 first)
 * Range:     u8 n <= 12, u16 n <= 18, u32 n <= 18, u64 n <= 18, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A173074_found = NULL;
static size_t A173074_cnt = 0, A173074_cap = 0;
static uint64_t A173074_k = 0;
static uint64_t A173074_c5 = 0, A173074_c1 = 0, A173074_np = 0;

static void A173074_step(void)
{
    uint64_t k = ++A173074_k;
    if (A173074_c5 == 0) A173074_c5 = 2;
    else if (A173074_c5 == 2) A173074_c5 = 5;
    else { do { A173074_c5 += 6; } while (!is_prime_u64(A173074_c5)); }

    if (A173074_c1 == 0) A173074_c1 = 3;
    else if (A173074_c1 == 3) A173074_c1 = 7;
    else { do { A173074_c1 += 6; } while (!is_prime_u64(A173074_c1)); }

    if (k == 1) A173074_np = 0;
    else { do { A173074_np++; } while (is_prime_u64(A173074_np)); }

    uint64_t d = (A173074_c5 > A173074_c1) ? (A173074_c5 - A173074_c1) : (A173074_c1 - A173074_c5);
    uint64_t t = A173074_np - (k - 1);
    if (d == 2 * t) {
        if (A173074_cnt == A173074_cap) {
            A173074_cap = A173074_cap ? A173074_cap * 2 : 32;
            A173074_found = (uint64_t *)realloc(A173074_found, A173074_cap * sizeof(uint64_t));
        }
        A173074_found[A173074_cnt++] = k;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A173074_cnt < (size_t)n) A173074_step();
    return (seq_t)A173074_found[n - 1];
}
