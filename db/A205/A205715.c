/*
 * A205715  Prime(A205713(n)), the n-th number s(j) such that 9 divides
 *          s(k)-s(j), where the pairs (k,j) are given by A205712 and A205713.
 * https://oeis.org/A205715
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = prime(A205713(n)); search. List primes in order; for each
 *            prime p(k), write down every earlier prime p(j) == p(k) (mod 9),
 *            smallest first; a(n) is the n-th prime written
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A205715_cum = NULL;
static size_t A205715_cnt = 0, A205715_cap = 0;
static uint64_t *A205715_lst[9];
static size_t A205715_lcnt[9], A205715_lcap[9];
static unsigned char *A205715_res = NULL;
static uint64_t A205715_last = 1;

seq_t a(idx_t n)
{
    while (A205715_cnt == 0 || A205715_cum[A205715_cnt - 1] < (uint64_t)n) {
        uint64_t c = A205715_last + 1;
        while (!is_prime_u64(c)) ++c;
        A205715_last = c;
        if (A205715_cnt + 1 > A205715_cap) {
            A205715_cap = A205715_cap ? A205715_cap * 2 : 256;
            A205715_cum = (uint64_t *)realloc(A205715_cum, A205715_cap * sizeof(uint64_t));
            A205715_res = (unsigned char *)realloc(A205715_res, A205715_cap);
            if (!A205715_cum || !A205715_res) exit(EXIT_FAILURE);
        }
        unsigned r = (unsigned)(c % 9);
        uint64_t prev = A205715_cnt ? A205715_cum[A205715_cnt - 1] : 0;
        A205715_cum[A205715_cnt] = prev + (uint64_t)A205715_lcnt[r];
        A205715_res[A205715_cnt] = (unsigned char)r;
        if (A205715_lcnt[r] + 1 > A205715_lcap[r]) {
            A205715_lcap[r] = A205715_lcap[r] ? A205715_lcap[r] * 2 : 64;
            A205715_lst[r] = (uint64_t *)realloc(A205715_lst[r], A205715_lcap[r] * sizeof(uint64_t));
            if (!A205715_lst[r]) exit(EXIT_FAILURE);
        }
        A205715_lst[r][A205715_lcnt[r]++] = c;
        A205715_cnt++;
    }
    size_t lo = 0, hi = A205715_cnt - 1;
    while (lo < hi) {
        size_t mid = (lo + hi) >> 1;
        if (A205715_cum[mid] >= (uint64_t)n) hi = mid; else lo = mid + 1;
    }
    uint64_t prev = lo ? A205715_cum[lo - 1] : 0;
    uint64_t off = (uint64_t)n - prev - 1;
    return (seq_t)A205715_lst[A205715_res[lo]][off];
}
