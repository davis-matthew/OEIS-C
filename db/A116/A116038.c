/*
 * A116038  n+p(n)+p(p(n)) is a brilliant number (A078972), where p(n) denotes
 *          the n-th prime.
 * https://oeis.org/A116038
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that k + p(k) + p(p(k)) is a brilliant number
 *            (A078972); found by sieve and search, p(k) = k-th prime
 * Range:     u8 n <= 10, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

static unsigned char *A116038_comp = NULL;
static uint32_t *A116038_pr = NULL;
static size_t A116038_pc = 0;
static uint64_t A116038_L = 0;

static void A116038_build(uint64_t L)
{
    free(A116038_comp);
    free(A116038_pr);
    A116038_L = L;
    A116038_comp = (unsigned char *)calloc((size_t)(L + 1), 1);
    if (!A116038_comp) abort();
    for (uint64_t p = 2; p * p <= L; ++p) {
        if (!A116038_comp[p]) {
            for (uint64_t m = p * p; m <= L; m += p) A116038_comp[m] = 1;
        }
    }
    size_t c = 0;
    for (uint64_t i = 2; i <= L; ++i) if (!A116038_comp[i]) ++c;
    A116038_pr = (uint32_t *)malloc((c + 1) * sizeof(uint32_t));
    if (!A116038_pr) abort();
    size_t j = 0;
    for (uint64_t i = 2; i <= L; ++i) if (!A116038_comp[i]) A116038_pr[j++] = (uint32_t)i;
    A116038_pc = c;
}

static int A116038_digits(uint64_t x)
{
    int d = 0;
    while (x) { ++d; x /= 10; }
    return d;
}

static int A116038_brilliant(uint64_t m)
{
    if (m < 4) return 0;
    uint64_t q = 0;
    for (size_t i = 0; i < A116038_pc; ++i) {
        uint64_t p = A116038_pr[i];
        if (p * p > m) break;
        if (m % p == 0) { q = p; break; }
    }
    if (!q) return 0;
    uint64_t r = m / q;
    if (A116038_digits(q) != A116038_digits(r)) return 0;
    if (r <= A116038_L) return !A116038_comp[r];
    for (size_t i = 0; i < A116038_pc; ++i) {
        uint64_t p = A116038_pr[i];
        if (p * p > r) break;
        if (r % p == 0) return 0;
    }
    return 1;
}

seq_t a(idx_t n)
{
    static uint64_t *found = NULL;
    static size_t fcount = 0, fcap = 0;
    static uint64_t next_k = 1;

    if (n < 1) return (seq_t)0;
    if (!A116038_pr) A116038_build(1u << 16);

    while (fcount < (size_t)n) {
        uint64_t k = next_k;
        if (k > A116038_pc) { A116038_build(A116038_L * 2); continue; }
        uint64_t pk = A116038_pr[k - 1];
        if (pk > A116038_pc) { A116038_build(A116038_L * 2); continue; }
        uint64_t ppk = A116038_pr[pk - 1];
        uint64_t m = k + pk + ppk;
        if (A116038_brilliant(m)) {
            if (fcount == fcap) {
                fcap = fcap ? fcap * 2 : 64;
                found = (uint64_t *)realloc(found, fcap * sizeof(uint64_t));
                if (!found) abort();
            }
            found[fcount++] = k;
        }
        ++next_k;
    }
    return (seq_t)found[(size_t)n - 1];
}
