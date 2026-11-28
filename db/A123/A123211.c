/*
 * A123211  Terms in A006512 containing the digit "6" at least once, such that
 *          changing every "6" to a "9" and vice versa yields a larger term in
 *          A006512.
 * https://oeis.org/A123211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn, less
 * Formula:   search over A006512 terms p containing digit 6; swap digits
 *            6<->9 to get q; a(n) = n-th such p with q > p and q in A006512
 *            (q and q-2 prime)
 * Range:     u8 none, u16 n <= 15, u32 n <= 33, u64 n <= 33, u128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static bool A123211_twin(uint64_t p)
{
    return p >= 5 && is_prime_u64(p) && is_prime_u64(p - 2);
}

static uint64_t *A123211_terms = 0;
static uint64_t A123211_cnt = 0;
static uint64_t A123211_cap = 0;
static uint64_t A123211_next = 5;

seq_t a(idx_t n)
{
    while (A123211_cnt < (uint64_t)n) {
        uint64_t p = A123211_next;
        A123211_next += 2;
        if (!A123211_twin(p)) continue;
        uint64_t x = p, place = 1, q = 0;
        bool has6 = false;
        while (x > 0) {
            uint64_t d = x % 10;
            x /= 10;
            if (d == 6) { d = 9; has6 = true; }
            else if (d == 9) d = 6;
            q += d * place;
            place *= 10;
        }
        if (!has6 || q <= p) continue;
        if (!A123211_twin(q)) continue;
        if (A123211_cnt == A123211_cap) {
            A123211_cap = A123211_cap ? A123211_cap * 2 : 64;
            A123211_terms = (uint64_t *)realloc(A123211_terms, A123211_cap * sizeof(uint64_t));
        }
        A123211_terms[A123211_cnt++] = p;
    }
    return (seq_t)A123211_terms[(uint64_t)n - 1];
}
