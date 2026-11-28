/*
 * A171153  Numbers that are not in A169606.
 * https://oeis.org/A171153
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th positive integer not in A169606, where A169606:
 *            a(2k-1) = prime(k+2)-3, a(2k) = prime(k+2)-2; computed by a
 *            linear scan
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint32_t A169606_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
    }

    while (sz < (size_t)k) {
        if (sz == 0) {
            pr[sz++] = 2;
            continue;
        }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) {
            cand += 2;
            continue;
        }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }
    return pr[(size_t)k - 1];
}

static seq_t A169606_a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t prime_index = (n + 1) / 2 + 2;
    uint32_t p = A169606_get_prime(prime_index);
    seq_t prime = (seq_t)p;
    if (n & 1U) prime -= (seq_t)3;
    else        prime -= (seq_t)2;
    return prime;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t j = 1;
    seq_t t = A169606_a(j);
    idx_t count = 0;
    seq_t m = (seq_t)0;
    while (count < n) {
        m++;
        while (t < m) {
            j++;
            t = A169606_a(j);
        }
        if (t != m) count++;
    }
    return m;
}
