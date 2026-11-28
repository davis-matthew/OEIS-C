/*
 * A242065  Smallest k such that the union of {A242059(i): 1 <= i <= k} and
 *          {A242060(i): 1 <= i <= k} includes all primes {5, ..., prime(n)}.
 * https://oeis.org/A242065
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that every prime 5..prime(n) occurs among
 *            A242059(1..k) and A242060(1..k); computed by incremental search
 *            of both sequences
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A242065_lpf3(uint64_t x)
{
    while (x > 0 && x % 3ULL == 0ULL) x /= 3ULL;
    if (x <= 1ULL) return 1ULL;
    if (x % 2ULL == 0ULL) return 2ULL;
    for (uint64_t i = 5ULL; i <= x / i; i += 2ULL)
        if (x % i == 0ULL) return i;
    return x;
}

static uint64_t *A242065_A = NULL;
static uint64_t *A242065_B = NULL;
static size_t A242065_len = 0, A242065_cap = 0;
static uint64_t A242065_mA = 4ULL, A242065_prevA = 1ULL;
static uint64_t A242065_mB = 6ULL;

static void A242065_grow(void)
{
    /* generate one more term of each sequence */
    uint64_t ta = 0, tb = 0;
    for (;;) {
        uint64_t l1 = A242065_lpf3(A242065_mA - 1ULL);
        bool hit = l1 < A242065_prevA;
        A242065_prevA = l1;
        A242065_mA += 2ULL;
        if (hit) { ta = l1; break; }
    }
    for (;;) {
        uint64_t m = A242065_mB;
        A242065_mB += 2ULL;
        uint64_t l3 = A242065_lpf3(m - 3ULL);
        if (A242065_lpf3(m - 1ULL) > l3) { tb = l3; break; }
    }
    if (A242065_len == A242065_cap) {
        size_t nc = A242065_cap ? A242065_cap * 2 : 128;
        A242065_A = (uint64_t *)realloc(A242065_A, nc * sizeof(uint64_t));
        A242065_B = (uint64_t *)realloc(A242065_B, nc * sizeof(uint64_t));
        A242065_cap = nc;
    }
    A242065_A[A242065_len] = ta;
    A242065_B[A242065_len] = tb;
    A242065_len++;
}

static bool A242065_isprime(uint64_t x)
{
    if (x < 2) return false;
    for (uint64_t i = 2; i <= x / i; i++)
        if (x % i == 0) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    uint64_t cnt = 0, p = 1;
    uint64_t best = 0;
    while (cnt < (uint64_t)n) {
        p++;
        if (A242065_isprime(p)) {
            cnt++;
            if (p >= 5) {
                size_t k = 0;
                for (;;) {
                    while (k >= A242065_len) A242065_grow();
                    if (A242065_A[k] == p || A242065_B[k] == p) break;
                    k++;
                }
                if ((uint64_t)(k + 1) > best) best = (uint64_t)(k + 1);
            }
        }
    }
    return (seq_t)best;
}
