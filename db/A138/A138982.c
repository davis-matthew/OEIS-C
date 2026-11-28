/*
 * A138982  Primes not in A138980.
 * https://oeis.org/A138982
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p that the greedy construction of A138980
 *            skips (A138980: a(0)=1, then take each prime p in order if 1+sum
 *            of chosen terms+p is composite). Computed by a search over
 *            primes
 * Range:     u8 n <= 3, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static seq_t *A138982_terms = NULL;
static size_t A138982_cnt = 0;
static size_t A138982_cap = 0;
static uint64_t A138982_p = 1;    /* last prime examined (1 = none yet) */
static uint64_t A138982_sum = 1;  /* sum of A138980 terms chosen so far, a(0)=1 */

static void A138982_extend(size_t n)
{
    while (A138982_cnt < n) {
        uint64_t p = A138982_p + 1;
        while (!is_prime_u64(p)) p++;
        A138982_p = p;
        if (!is_prime_u64(A138982_sum + p)) {
            /* in A138980 */
            A138982_sum += p;
        } else {
            if (A138982_terms == NULL) {
                A138982_cap = 64;
                A138982_terms = mem_new(seq_t, A138982_cap);
            } else if (A138982_cnt == A138982_cap) {
                A138982_cap *= 2;
                A138982_terms = mem_resize(seq_t, A138982_terms, A138982_cap);
            }
            A138982_terms[A138982_cnt++] = (seq_t)p;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A138982_extend((size_t)n);
    return A138982_terms[(size_t)n - 1];
}
