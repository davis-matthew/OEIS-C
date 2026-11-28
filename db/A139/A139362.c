/*
 * A139362  Values of m such that A139361(n)=4m+1.
 * https://oeis.org/A139362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A139361(n)-1)/4, where A139361(n) = A080478(n)^2 +
 *            A080478(n+1)^2 is prime; computed by search with memoisation
 * Range:     u8 n <= 4, u16 n <= 34, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/is_prime_u64.h"

static bool A139362_fits_u64(seq_t v)
{
    if (sizeof(seq_t) <= 8) return true;
    return !((seq_t)UINT64_MAX < v);
}

static bool A139362_is_prime(seq_t n) {
    if (n < 2) return false;
    if (A139362_fits_u64(n)) return is_prime_u64((uint64_t)n);
    if (n == 2 || n == 3) return true;
    if ((n & 1) == 0) return false;

    seq_t d = n - 1;
    unsigned s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }

    static const int base_list[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    const int num_bases = sizeof(base_list)/sizeof(base_list[0]);

    for (int i = 0; i < num_bases; i++) {
        seq_t b = (seq_t)base_list[i];
        if (b >= n) continue;

        seq_t x = 1;
        seq_t pw = b % n;
        seq_t ex = d;
        while (ex > 0) {
            if (ex & 1) x = (x * pw) % n;
            pw = (pw * pw) % n;
            ex >>= 1;
        }

        if (x == 1 || x == n-1) continue;

        bool cont = false;
        for (unsigned r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n-1) { cont = true; break; }
        }
        if (!cont) return false;
    }
    return true;
}

static seq_t *A139362_vals = NULL;
static size_t A139362_len = 0;
static size_t A139362_cap = 0;
static seq_t *A139362_pr = NULL;
static size_t A139362_plen = 0;
static size_t A139362_pcap = 0;

static void A139362_ensure(seq_t **arr, size_t *cap, size_t needed)
{
    if (*cap < needed) {
        size_t new_cap = *cap ? *cap * 2 : 16;
        while (new_cap < needed) new_cap <<= 1;
        seq_t *tmp = mem_resize(seq_t, *arr, new_cap);
        *arr = tmp;
        *cap = new_cap;
    }
}

static seq_t A139361_a(idx_t n)
{
    if (n == 0) return 0;

    if (A139362_len == 0) {
        A139362_ensure(&A139362_vals, &A139362_cap, 2);
        A139362_vals[0] = 1;
        A139362_len = 1;
    }

    while (A139362_len <= (size_t)n) {
        seq_t prev = A139362_vals[A139362_len - 1];
        seq_t cand = prev + 1;
        seq_t sum;

        for (;;) {
            sum = prev * prev + cand * cand;
            if (A139362_is_prime(sum)) break;
            ++cand;
        }

        A139362_ensure(&A139362_vals, &A139362_cap, A139362_len + 1);
        A139362_vals[A139362_len] = cand;
        ++A139362_len;

        A139362_ensure(&A139362_pr, &A139362_pcap, A139362_plen + 1);
        A139362_pr[A139362_plen] = sum;
        ++A139362_plen;
    }

    return A139362_pr[n - 1];
}

seq_t a(idx_t n)
{
    return (A139361_a(n) - 1) / 4;
}
