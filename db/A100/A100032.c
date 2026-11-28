/*
 * A100032  Bisection of A005384.
 * https://oeis.org/A100032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A005384(2*n); search for Sophie Germain primes p (p and
 *            2p+1 prime), taking every second one
 * Range:     u8 n <= 6, u16 n <= 237, u32 n <= 10431, u64 n <= 10431,
 *            u128 n <= 10431, big any n
 * Validated: full, pass, 10431 terms through n = 10431 (2026-11-26)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static seq_t *A005384_cache = NULL;
static idx_t A005384_cache_len = 0;
static idx_t A005384_highest = 0;

static seq_t A005384_a(idx_t n) {
    if (n < 1) return 0;

    if (A005384_cache == NULL) {
        A005384_cache_len = (n < 1000) ? 1000 : n * 2;
        A005384_cache = mem_new(seq_t, A005384_cache_len);
    } else if (n > A005384_cache_len) {
        idx_t new_len = A005384_cache_len * 2;
        while (new_len < n) new_len *= 2;
        seq_t *nc = mem_new(seq_t, new_len);
        for (idx_t i = 0; i < A005384_cache_len; i++) nc[i] = A005384_cache[i];
        mem_free(A005384_cache);
        A005384_cache = nc;
        A005384_cache_len = new_len;
    }

    if (n <= A005384_highest) return A005384_cache[n - 1];

    seq_t p;
    idx_t count;
    if (A005384_highest == 0) {
        p = 2;
        count = 0;
    } else {
        p = A005384_cache[A005384_highest - 1];
        count = A005384_highest;
        p = (p == 2) ? 3 : p + 2;
    }

    while (count < n) {
        if (is_prime_u64((uint64_t)p)) {
            seq_t q = 2 * p + 1;
            if (is_prime_u64((uint64_t)q)) {
                count++;
                A005384_cache[count - 1] = p;
                A005384_highest = count;
            }
        }
        p = (p == 2) ? 3 : p + 2;
    }

    return A005384_cache[n - 1];
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    return A005384_a(2 * n);
}
