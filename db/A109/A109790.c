/*
 * A109790  Numbers k such that A083186(k) is prime.
 * https://oeis.org/A109790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A083186(k) = Sum_{j=1..k}
 *            prime(prime(j)) is prime; found by a sieve and a running sum
 * Range:     u8 n <= 5, u16 n <= 13, u32 n <= 420, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static uint32_t *A109790_pr = NULL;
static size_t A109790_cnt = 0;
static uint64_t A109790_lim = 0;

static bool A109790_sieve(uint64_t L)
{
    unsigned char *s = (unsigned char *)calloc((size_t)L + 1, 1);
    if (!s) return false;
    size_t c = 0;
    for (uint64_t i = 2; i <= L; i++) {
        if (!s[i]) {
            c++;
            for (uint64_t j = i * i; j <= L; j += i) s[j] = 1;
        }
    }
    uint32_t *p = (uint32_t *)malloc((c + 1) * sizeof(uint32_t));
    if (!p) { free(s); return false; }
    size_t m = 0;
    for (uint64_t i = 2; i <= L; i++)
        if (!s[i]) p[m++] = (uint32_t)i;
    free(s);
    free(A109790_pr);
    A109790_pr = p;
    A109790_cnt = c;
    A109790_lim = L;
    return true;
}

seq_t a(idx_t n)
{
    static idx_t *found = NULL;
    static size_t nfound = 0, fcap = 0;
    static uint64_t j = 0;       /* number of terms of the sum processed */
    static seq_t sum = 0;

    if (n == 0) return 0;
    if (A109790_pr == NULL) {
        if (!A109790_sieve(1u << 22)) abort();
    }
    while (nfound < (size_t)n) {
        uint64_t jj = j + 1;
        while (jj > A109790_cnt || (uint64_t)A109790_pr[jj - 1] > A109790_cnt) {
            if (A109790_lim >= (1ull << 31)) return 0;
            if (!A109790_sieve(A109790_lim * 2)) abort();
        }
        uint64_t p = A109790_pr[jj - 1];
        uint64_t q = A109790_pr[p - 1];
        sum += (seq_t)q;
        j = jj;
        if (is_prime_seq(sum)) {
            if (nfound == fcap) {
                size_t nc = fcap ? fcap * 2 : 1024;
                idx_t *t = (idx_t *)realloc(found, nc * sizeof(idx_t));
                if (!t) abort();
                found = t;
                fcap = nc;
            }
            found[nfound++] = (idx_t)j;
        }
    }
    return (seq_t)found[n - 1];
}
