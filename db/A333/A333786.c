/*
 * A333786  a(n) is the first occurrence of n in A332809.
 * https://oeis.org/A333786
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{ m : A332809(m) = n }, found by a search over m.
 *            A332809 is computed by a sieve using the recurrence A332809(1) =
 *            1, A332809(m) = Sum_{i=0..e} A332809(k*(q-1)^i), where q is the
 *            greatest prime factor of m, q^e || m, and k = m/q^e
 * Range:     u8 n <= 37, u16 n <= 567, u32 n <= 15966, u64 n <= 15966,
 *            u128 n <= 15966, big any n
 * Validated: full, pass, 15966 terms through n = 15966 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A333786_B 32768

static uint32_t *A333786_C = NULL;      /* A332809 values, index m */
static uint64_t A333786_Ccap = 0;
static uint64_t A333786_Cn = 0;         /* computed for all m < Cn */
static uint64_t *A333786_first = NULL;  /* first m with given count */
static size_t A333786_fcap = 0;
static uint32_t *A333786_primes = NULL;
static size_t A333786_np = 0;
static uint64_t A333786_plim = 0;
static uint32_t A333786_rem[A333786_B];
static uint32_t A333786_gp[A333786_B];

static void A333786_build_primes(uint64_t lim)
{
    char *comp = (char *)calloc(lim + 1, 1);
    free(A333786_primes);
    A333786_primes = (uint32_t *)malloc((lim + 1) * sizeof(uint32_t));
    A333786_np = 0;
    for (uint64_t i = 2; i <= lim; i++) {
        if (!comp[i]) {
            A333786_primes[A333786_np++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A333786_plim = lim;
}

static void A333786_record(uint32_t cnt, uint64_t m)
{
    if ((size_t)cnt >= A333786_fcap) {
        size_t nf = A333786_fcap ? A333786_fcap : 1024;
        while (nf <= (size_t)cnt) nf *= 2;
        uint64_t *p = (uint64_t *)calloc(nf, sizeof(uint64_t));
        if (A333786_first) {
            memcpy(p, A333786_first, A333786_fcap * sizeof(uint64_t));
            free(A333786_first);
        }
        A333786_first = p;
        A333786_fcap = nf;
    }
    if (A333786_first[cnt] == 0) A333786_first[cnt] = m;
}

static void A333786_extend(void)
{
    if (A333786_Cn == 0) {
        A333786_Ccap = 1u << 16;
        A333786_C = (uint32_t *)calloc(A333786_Ccap, sizeof(uint32_t));
        A333786_C[1] = 1;
        A333786_record(1, 1);
        A333786_Cn = 2;
    }
    uint64_t lo = A333786_Cn, hi = lo + A333786_B;
    if (hi > A333786_Ccap) {
        /* grow by an eighth, not by doubling: a(n) passes 3*10^8 near
           n = 16000, where doubling would ask for 2 GB */
        uint64_t nc = A333786_Ccap + A333786_Ccap / 8;
        if (nc < hi) nc = hi;
        uint32_t *p = (uint32_t *)realloc(A333786_C, nc * sizeof(uint32_t));
        if (!p) abort();
        A333786_C = p;
        A333786_Ccap = nc;
    }
    if (A333786_plim * A333786_plim < hi) {
        uint64_t s = 1;
        while (s * s < hi) s++;
        A333786_build_primes(2 * s + 16);
    }
    for (uint64_t i = 0; i < A333786_B; i++) {
        A333786_rem[i] = (uint32_t)(lo + i);
        A333786_gp[i] = 1;
    }
    for (size_t pi = 0; pi < A333786_np; pi++) {
        uint64_t p = A333786_primes[pi];
        if (p * p > hi - 1) break;
        uint64_t start = ((lo + p - 1) / p) * p;
        for (uint64_t j = start; j < hi; j += p) {
            uint64_t i = j - lo;
            uint32_t r = A333786_rem[i];
            while (r % p == 0) r /= (uint32_t)p;
            A333786_rem[i] = r;
            A333786_gp[i] = (uint32_t)p;
        }
    }
    for (uint64_t i = 0; i < A333786_B; i++) {
        uint64_t m = lo + i, q, k;
        unsigned e = 0;
        if (A333786_rem[i] > 1) {
            q = A333786_rem[i];
            e = 1;
            k = m / q;
        } else {
            q = A333786_gp[i];
            k = m;
            while (k % q == 0) { k /= q; e++; }
        }
        uint64_t sum = A333786_C[k], t = k;
        for (unsigned j = 1; j <= e; j++) {
            t *= (q - 1);
            sum += A333786_C[t];
        }
        A333786_C[m] = (uint32_t)sum;
        A333786_record((uint32_t)sum, m);
    }
    A333786_Cn = hi;
}

seq_t a(idx_t n)
{
    size_t want = (size_t)n;
    while (want >= A333786_fcap || A333786_first[want] == 0)
        A333786_extend();
    return (seq_t)A333786_first[want];
}
