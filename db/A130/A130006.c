/*
 * A130006  Prime numbers arising from A050704.
 * https://oeis.org/A130006
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = k - sopfr(k), where k = A050704(n) is the n-th composite
 *            with k - sopfr(k) prime (sieve + search)
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

static uint32_t *A130006_spf = NULL;
static size_t    A130006_spf_size = 0;

static void A130006_recompute_spf(size_t N)
{
    uint32_t *new_spf = (uint32_t*)calloc(N + 1, sizeof(uint32_t));
    if (!new_spf) return;

    size_t prime_cap = N / 10 + 1;
    uint32_t *primes = (uint32_t*)malloc(prime_cap * sizeof(uint32_t));
    if (!primes) {
        free(new_spf);
        return;
    }
    size_t prime_cnt = 0;

    for (size_t i = 2; i <= N; ++i) {
        if (new_spf[i] == 0) {
            new_spf[i] = (uint32_t)i;
            if (prime_cnt == prime_cap) {
                prime_cap <<= 1;
                uint32_t *tmp = (uint32_t*)realloc(primes, prime_cap * sizeof(uint32_t));
                if (!tmp) {
                    free(primes);
                    free(new_spf);
                    return;
                }
                primes = tmp;
            }
            primes[prime_cnt++] = (uint32_t)i;
        }
        for (size_t j = 0; j < prime_cnt; ++j) {
            uint32_t p = primes[j];
            uint64_t prod = (uint64_t)i * p;
            if (p > new_spf[i] || prod > N) break;
            new_spf[prod] = p;
        }
    }

    free(A130006_spf);
    free(primes);
    A130006_spf = new_spf;
    A130006_spf_size = N + 1;
}

seq_t a(idx_t n)
{
    static seq_t *terms = NULL;
    static size_t terms_cap = 0;
    static size_t terms_len = 0;
    static uint32_t current_k = 2;

    if (n == 0) return (seq_t)0;

    if (current_k >= A130006_spf_size) {
        size_t new_limit = A130006_spf_size ? A130006_spf_size * 2 : 1024;
        while (new_limit <= current_k) new_limit <<= 1;
        A130006_recompute_spf(new_limit);
    }

    while (terms_len < (size_t)n) {
        uint32_t t = current_k;
        seq_t sum_pf = 0;
        while (t > 1) {
            uint32_t p = A130006_spf[t];
            sum_pf += (seq_t)p;
            t /= p;
        }

        if (A130006_spf[current_k] != current_k) {
            seq_t diff_seq = (seq_t)current_k - sum_pf;
            idx_t diff = (idx_t)diff_seq;
            if (diff > 1 && is_prime(diff)) {
                if (terms_len == terms_cap) {
                    size_t ncap = terms_cap ? terms_cap << 1 : 16;
                    seq_t *nt = mem_resize(seq_t, terms, ncap);
                    if (!nt) return (seq_t)0;
                    terms = nt;
                    terms_cap = ncap;
                }
                terms[terms_len++] = diff_seq;
            }
        }

        ++current_k;
        if (current_k >= A130006_spf_size) {
            size_t new_limit = A130006_spf_size ? A130006_spf_size * 2 : 1024;
            while (new_limit <= current_k) new_limit <<= 1;
            A130006_recompute_spf(new_limit);
        }
    }

    return terms[n - 1];
}
