/*
 * A264737  Primes which divide some term of A000085 (numbers of involutions).
 * https://oeis.org/A264737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th prime p such that p divides some A000085(k); tested
 *            by iterating T(k) = T(k-1) + (k-1)*T(k-2) mod p, T(0)=T(1)=1,
 *            until 0 appears or the state at k = 1 mod p repeats
 * Range:     u8 n <= 34, u16 n <= 4000, u32 n <= 4000, u64 n <= 4000,
 *            u128 n <= 4000, big any n
 * Validated: full, pass, 4000 terms through n = 4000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A264737_seen = 0;
static size_t A264737_cap = 0;
static uint32_t A264737_stamp = 0;

static int A264737_isprime(uint64_t x)
{
    uint64_t d;
    if (x < 2) return 0;
    if (x % 2 == 0) return x == 2;
    for (d = 3; d * d <= x; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static int A264737_member(uint64_t p)
{
    uint64_t prev = 1, cur = 1, n, r = 1;
    if (A264737_cap < p + 1) {
        free(A264737_seen);
        A264737_cap = p + 1 + p / 2;
        A264737_seen = (uint32_t *)calloc(A264737_cap, sizeof(uint32_t));
        A264737_stamp = 0;
    }
    A264737_stamp++;
    for (n = 2;; n++) {
        uint64_t nx = (cur + ((n - 1) % p) * prev) % p;
        prev = cur;
        cur = nx;
        if (cur == 0) return 1;
        r++;
        if (r == p + 1) r = 1;
        if (r == 1) { /* n = 1 mod p: T(n) == T(n-1) */
            if (A264737_seen[cur] == A264737_stamp) return 0;
            A264737_seen[cur] = A264737_stamp;
        }
    }
}

seq_t a(idx_t n)
{
    static uint64_t *list = 0;
    static size_t cnt = 0, cap = 0;
    static uint64_t next = 2;
    while (cnt < (size_t)n) {
        if (A264737_isprime(next) && A264737_member(next)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                list = (uint64_t *)realloc(list, cap * sizeof(uint64_t));
            }
            list[cnt++] = next;
        }
        next++;
    }
    return (seq_t)list[n - 1];
}
