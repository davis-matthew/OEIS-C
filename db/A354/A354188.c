/*
 * A354188  a(n) = 1 if phi(A267099(n)) is equal to phi(n), and 0 otherwise.
 *          Here A267099 is fully multiplicative involution swapping the
 *          positions of 4k+1 and 4k+3 primes, and phi is Euler totient
 *          function.
 * https://oeis.org/A354188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   not stated
 * Range:     u8 n <= 539, u16 n <= 100000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* A354188: a(n) = 1 if phi(A267099(n)) == phi(n), 0 otherwise. */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_PRIME 20000           /* enough for n up to ~10 000 */

/* static data */
static uint32_t primes_arr[3000];
static size_t primes_cnt = 0;     /* number of primes <= MAX_PRIME */

static uint32_t primes1[1700];
static uint32_t primes3[1700];
static size_t cnt1 = 0, cnt3 = 0;

static uint64_t prime_map[MAX_PRIME + 1] = {0};

/* ------------------------------------------------------------------ */
/* initialization routine: sieve primes and build the prime involution */
/* ------------------------------------------------------------------ */
static void init_primes(void)
{
    static bool done = false;
    if (done) return;
    done = true;

    bool is_comp[MAX_PRIME + 1];
    for (size_t i = 0; i <= MAX_PRIME; ++i) is_comp[i] = false;
    for (size_t i = 2; i * i <= MAX_PRIME; ++i) {
        if (!is_comp[i]) {
            for (size_t j = i * i; j <= MAX_PRIME; j += i) is_comp[j] = true;
        }
    }
    for (size_t i = 2; i <= MAX_PRIME; ++i) {
        if (!is_comp[i]) primes_arr[primes_cnt++] = (uint32_t)i;
    }

    for (size_t i = 0; i < primes_cnt; ++i) {
        uint32_t p = primes_arr[i];
        if (p % 4 == 1) {
            primes1[cnt1++] = p;
        } else if (p % 4 == 3) {
            primes3[cnt3++] = p;
        }
    }

    size_t pairs = cnt1 < cnt3 ? cnt1 : cnt3;
    for (size_t i = 0; i < pairs; ++i) {
        prime_map[primes1[i]] = primes3[i];
        prime_map[primes3[i]] = primes1[i];
    }
    prime_map[2] = 2;     /* 2 is fixed by the involution */
}

/* ------------------------------------------------------------------ */
/* helper: map a prime via the involution (fails gracefully for >MAX)  */
/* ------------------------------------------------------------------ */
/* the i-th prime = 1 (mod 4) <-> the i-th prime = 3 (mod 4), 2 fixed; the
   sieve grows until the partner exists (the old fixed table stopped at
   20000 and left primes near it mapped to themselves: a(19759) wrong) */
static uint64_t map_prime(uint64_t p)
{
    static uint32_t *L1 = NULL, *L3 = NULL;
    static size_t n1 = 0, n3 = 0;
    static uint64_t lim = 0;
    size_t i;
    if (p == 2) return 2;
    for (;;) {
        if (p <= lim) {
            uint32_t *own = (p % 4 == 1) ? L1 : L3, *oth = (p % 4 == 1) ? L3 : L1;
            size_t no = (p % 4 == 1) ? n1 : n3, nt = (p % 4 == 1) ? n3 : n1;
            size_t lo = 0, hi = no;
            while (lo < hi) { size_t mid = (lo + hi) / 2; if (own[mid] < p) lo = mid + 1; else hi = mid; }
            i = lo;
            if (i < nt) return oth[i];
        }
        {
            uint64_t L = lim ? 2 * lim : (p > 10000 ? 4 * p : 40000), a, b;
            unsigned char *c = (unsigned char *)calloc(L + 1, 1);
            if (!c) exit(EXIT_FAILURE);
            for (a = 2; a * a <= L; a++) if (!c[a]) for (b = a * a; b <= L; b += a) c[b] = 1;
            free(L1); free(L3);
            L1 = (uint32_t *)malloc((L / 2 + 1) * sizeof(uint32_t));
            L3 = (uint32_t *)malloc((L / 2 + 1) * sizeof(uint32_t));
            if (!L1 || !L3) exit(EXIT_FAILURE);
            n1 = n3 = 0;
            for (a = 3; a <= L; a += 2) if (!c[a]) { if (a % 4 == 1) L1[n1++] = (uint32_t)a; else L3[n3++] = (uint32_t)a; }
            free(c);
            lim = L;
        }
    }
}

/* ------------------------------------------------------------------ */
/* main function implementing the sequence                     */
/* ------------------------------------------------------------------ */
seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;          /* undefined before offset */
    init_primes();

    idx_t tmp = n;
    seq_t phi_n   = (seq_t)1;
    seq_t phi_f_n = (seq_t)1;

    /* factorization by trial division using precomputed primes */
    for (size_t i = 0; i < primes_cnt; ++i) {
        uint32_t p = primes_arr[i];
        if ((uint64_t)p * p > (uint64_t)tmp) break;
        if (tmp % p == 0) {
            size_t exp = 0;
            while (tmp % p == 0) {
                tmp /= p;
                ++exp;
            }

            /* compute p^exp as seq_t */
            seq_t p_pow = (seq_t)1;
            for (size_t k = 0; k < exp; ++k) p_pow *= (seq_t)p;
            /* phi part for this prime */
            seq_t part_n = (seq_t)(p - 1) * (p_pow / (seq_t)p);
            phi_n *= part_n;

            /* mapped prime */
            uint64_t f = map_prime(p);
            /* compute f^exp */
            seq_t f_pow = (seq_t)1;
            for (size_t k = 0; k < exp; ++k) f_pow *= (seq_t)f;
            seq_t part_f = (seq_t)(f - 1) * (f_pow / (seq_t)f);
            phi_f_n *= part_f;
        }
    }

    /* remaining prime factor (if any) */
    if (tmp > 1) {
        uint64_t p = (uint64_t)tmp;
        seq_t part_n = (seq_t)(p - 1);
        phi_n *= part_n;

        uint64_t f = map_prime(p);
        seq_t part_f = (seq_t)(f - 1);
        phi_f_n *= part_f;
    }

    return (phi_n == phi_f_n) ? (seq_t)1 : (seq_t)0;
}
