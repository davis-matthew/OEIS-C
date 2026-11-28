/*
 * A245452  Self-inverse permutation of nonnegative integers,
 *          A075158-conjugate of the inverse of gray code: a(n) = 1 +
 *          A075157(A006068(A075158(n-1))).
 * https://oeis.org/A245452
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + A075157(A006068(A075158(n-1)))
 * Range:     u8 n <= 16, u16 n <= 30, u32 n <= 60, u64 n <= 112,
 *            u128 n <= 232, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

#define A245452_PRIME_LIMIT 20000
static unsigned int A245452_primes[A245452_PRIME_LIMIT];
static size_t A245452_prime_count = 0;
static bool A245452_primes_ready = false;

static void A245452_init_primes(void)
{
    if (A245452_primes_ready) return;
    static bool is_composite[A245452_PRIME_LIMIT + 1];
    memset(is_composite, 0, sizeof(is_composite));
    for (int p = 2; p <= A245452_PRIME_LIMIT; ++p) {
        if (!is_composite[p]) {
            A245452_primes[A245452_prime_count++] = (unsigned int)p;
            if ((long long)p * p <= A245452_PRIME_LIMIT)
                for (int j = p * p; j <= A245452_PRIME_LIMIT; j += p)
                    is_composite[j] = true;
        }
    }
    A245452_primes_ready = true;
}

static seq_t A075158_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A245452_init_primes();

    idx_t m = n + 1;
    static unsigned char exp_arr[A245452_PRIME_LIMIT];
    memset(exp_arr, 0, sizeof(exp_arr));

    size_t p_max_idx = 0;
    idx_t tmp = m;
    for (size_t i = 0; i < A245452_prime_count; ++i) {
        unsigned int p = A245452_primes[i];
        if ((idx_t)p * (idx_t)p > tmp) break;
        int e = 0;
        while (tmp % p == 0) {
            tmp /= p;
            ++e;
        }
        if (e) {
            exp_arr[i] = (unsigned char)e;
            if (i > p_max_idx) p_max_idx = i;
        }
    }
    if (tmp > 1) {
        unsigned int p = (unsigned int)tmp;
        size_t lo = 0, hi = A245452_prime_count;
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (A245452_primes[mid] < p) lo = mid + 1;
            else hi = mid;
        }
        if (lo < A245452_prime_count && A245452_primes[lo] == p) {
            exp_arr[lo] = 1;
            if (lo > p_max_idx) p_max_idx = lo;
        }
    }
    if (p_max_idx == 0 && exp_arr[p_max_idx] == 0) return (seq_t)0;

    seq_t result = 0;
    int e0 = exp_arr[p_max_idx];
    for (int i = 0; i < e0; ++i) {
        result = (result << 1) | 1;
    }
    if (p_max_idx == 0) return result;

    int flag_zero = 1;
    for (int idx = (int)p_max_idx - 1; idx >= 0; --idx) {
        if (flag_zero) {
            int zeros = (int)exp_arr[idx] + 1;
            for (int j = 0; j < zeros; ++j)
                result <<= 1;
        } else {
            int ones = (int)exp_arr[idx] + 1;
            for (int j = 0; j < ones; ++j)
                result = (result << 1) | 1;
        }
        flag_zero ^= 1;
    }
    return result;
}

static seq_t A006068_a(seq_t n)
{
    seq_t result = n;
    seq_t shifted = n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

static seq_t A075157_a(seq_t n)
{
    A245452_init_primes();
    seq_t tmp = n;
    seq_t prod = (seq_t)1;
    size_t i = 0;
    while (tmp != 0 && i < A245452_prime_count) {
        int bit = (int)(tmp & 1);
        int len = 0;
        while (tmp != 0 && ((int)(tmp & 1) == bit)) {
            len++;
            tmp >>= 1;
        }
        int exp;
        if (tmp == 0 && bit == 1) exp = len;
        else exp = len - 1;
        seq_t p = (seq_t)A245452_primes[i];
        for (int e = 0; e < exp; ++e)
            prod *= p;
        i++;
    }
    return prod - (seq_t)1;
}

seq_t a(idx_t n)
{
    seq_t x = A075158_a(n - 1);
    x = A006068_a(x);
    return A075157_a(x) + (seq_t)1;
}
