/*
 * A134766  Primes among variant of permutational numbers A134750.
 * https://oeis.org/A134766
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among A134750 (permutations of {1..k} read in
 *            base k, k=1,2,...; each block in increasing order); computed by
 *            enumeration with primality testing
 * Range:     u8 n <= 6, u16 n <= 42, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static int A134766_K = 0;
static int A134766_perm[64];
static seq_t *A134766_primes = NULL;
static idx_t A134766_cnt = 0;
static idx_t A134766_cap = 0;

static bool A134766_next_perm(int *p, int k) {
    int i = k - 2;
    while (i >= 0 && p[i] > p[i + 1]) --i;
    if (i < 0) return false;
    int j = k - 1;
    while (p[j] < p[i]) --j;
    int t = p[i]; p[i] = p[j]; p[j] = t;
    for (int l = i + 1, r = k - 1; l < r; ++l, --r) {
        t = p[l]; p[l] = p[r]; p[r] = t;
    }
    return true;
}

static seq_t A134766_next_val(void) {
    if (A134766_K == 0) {
        A134766_K = 1;
        A134766_perm[0] = 1;
    } else if (!A134766_next_perm(A134766_perm, A134766_K)) {
        A134766_K++;
        for (int i = 0; i < A134766_K; ++i) A134766_perm[i] = i + 1;
    }
    seq_t v = 0;
    for (int i = 0; i < A134766_K; ++i)
        v = v * (seq_t)A134766_K + (seq_t)A134766_perm[i];
    return v;
}

seq_t a(idx_t n) {
    while (A134766_cnt < n) {
        seq_t v = A134766_next_val();
        if (is_prime_seq(v)) {
            if (A134766_cnt >= A134766_cap) {
                idx_t nc = A134766_cap ? A134766_cap * 2 : 64;
                if (A134766_primes == NULL)
                    A134766_primes = mem_new(seq_t, nc);
                else
                    A134766_primes = mem_resize(seq_t, A134766_primes, nc);
                A134766_cap = nc;
            }
            A134766_primes[A134766_cnt++] = v;
        }
    }
    return A134766_primes[n - 1];
}
