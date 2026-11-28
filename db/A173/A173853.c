/*
 * A173853  The smallest distance d>1 such that A033308(n+d)= A033308(n).
 * https://oeis.org/A173853
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) = smallest d >= 1 with A033308(n+d) = A033308(n),
 *            digits of the concatenated primes 2357111317... indexed from 1
 * Range:     u8 n <= 154, u16 n <= 154, u32 n <= 154, u64 n <= 154,
 *            u128 n <= 154, big any n
 * Validated: partial, pass, 154 terms through n = 154 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static unsigned char *A173853_buf = NULL;
static size_t A173853_len = 0, A173853_cap = 0;
static uint64_t A173853_last = 1;

static int A173853_isprime(uint64_t x)
{
    if (x < 2) return 0;
    if (x % 2 == 0) return x == 2;
    for (uint64_t i = 3; i * i <= x; i += 2)
        if (x % i == 0) return 0;
    return 1;
}

static void A173853_extend(void)
{
    uint64_t p = A173853_last + 1;
    while (!A173853_isprime(p)) p++;
    A173853_last = p;
    unsigned char tmp[24];
    int k = 0;
    uint64_t q = p;
    while (q) { tmp[k++] = (unsigned char)(q % 10); q /= 10; }
    if (A173853_len + (size_t)k > A173853_cap) {
        size_t nc = A173853_cap ? A173853_cap * 2 : 4096;
        unsigned char *nb = (unsigned char *)realloc(A173853_buf, nc);
        if (!nb) return;
        A173853_buf = nb;
        A173853_cap = nc;
    }
    while (k > 0) A173853_buf[A173853_len++] = tmp[--k];
}

seq_t a(idx_t n)
{
    size_t i = (size_t)(n - 1);
    size_t d = 1;
    for (;;) {
        while (A173853_len <= i + d) {
            size_t before = A173853_len;
            A173853_extend();
            if (A173853_len == before) return 0;
        }
        if (A173853_buf[i + d] == A173853_buf[i])
            return (seq_t)d;
        d++;
    }
}
