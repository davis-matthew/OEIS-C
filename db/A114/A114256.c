/*
 * A114256  Prime numbers in A014285.
 * https://oeis.org/A114256
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th prime among A014285(j) = Sum_{i=1..j}
 *            i*prime(i), j = 1, 2, 3,
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   is_prime_u128, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u128.h"

static uint64_t *A114256_pr = 0;
static size_t A114256_pcount = 0;
static size_t A114256_plimit = 1024;

static void A114256_ensure_primes(size_t need)
{
    if (A114256_pcount >= need) return;
    size_t limit = A114256_plimit;
    while (true) {
        char *comp = (char *)calloc(limit + 1, 1);
        if (!comp) return;
        size_t cnt = 0;
        for (size_t i = 2; i <= limit; i++) {
            if (!comp[i]) {
                cnt++;
                if (i * i <= limit)
                    for (size_t k = i * i; k <= limit; k += i) comp[k] = 1;
            }
        }
        if (cnt >= need) {
            uint64_t *arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
            if (!arr) { free(comp); return; }
            size_t c = 0;
            for (size_t i = 2; i <= limit; i++)
                if (!comp[i]) arr[c++] = (uint64_t)i;
            free(A114256_pr);
            A114256_pr = arr;
            A114256_pcount = cnt;
            A114256_plimit = limit * 2;
            free(comp);
            return;
        }
        free(comp);
        limit *= 2;
    }
}

static seq_t *A114256_found = 0;
static size_t A114256_fcount = 0;
static size_t A114256_fcap = 0;
static size_t A114256_j = 0;
static seq_t A114256_sum = 0;
static unsigned __int128 A114256_sum128 = 0;
static bool A114256_init = false;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (!A114256_init) {
        A114256_fcap = 64;
        A114256_found = mem_new(seq_t, A114256_fcap);
        A114256_init = true;
    }
    while (A114256_fcount < (size_t)n) {
        A114256_j++;
        A114256_ensure_primes(A114256_j);
        if (A114256_pcount < A114256_j) return 0;
        uint64_t p = A114256_pr[A114256_j - 1];
        A114256_sum += (seq_t)A114256_j * (seq_t)p;
        A114256_sum128 += (unsigned __int128)A114256_j * (unsigned __int128)p;
        if (is_prime_u128(A114256_sum128)) {
            if (A114256_fcount >= A114256_fcap) {
                A114256_fcap *= 2;
                A114256_found = mem_resize(seq_t, A114256_found, A114256_fcap);
            }
            A114256_found[A114256_fcount++] = A114256_sum;
        }
    }
    return A114256_found[n - 1];
}
