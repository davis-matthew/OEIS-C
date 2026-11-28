/*
 * A336927  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A335880(sigma(i)) = A335880(sigma(j)), for all i, j >= 1.
 * https://oeis.org/A336927
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of f(n) = A335880(sigma(n));
 *            computed by scanning n and numbering distinct pairs
 *            [A329697(sigma(n)), A331410(sigma(n))] in order of first
 *            appearance
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A336927_lpf(uint64_t m)
{
    uint64_t largest = 1;
    while ((m & 1ULL) == 0) { largest = 2; m >>= 1; }
    for (uint64_t f = 3; f <= m / f; f += 2) {
        if (m % f == 0) {
            largest = f;
            while (m % f == 0) m /= f;
        }
    }
    if (m > 1) largest = m;
    return largest;
}

static uint64_t A336927_down(uint64_t k)
{
    uint64_t c = 0;
    while (k & (k - 1)) {
        uint64_t p = A336927_lpf(k);
        k -= k / p;
        c++;
    }
    return c;
}

static uint64_t A336927_up(uint64_t k)
{
    uint64_t c = 0;
    while (k & (k - 1)) {
        uint64_t p = A336927_lpf(k);
        k += k / p;
        c++;
    }
    return c;
}

static uint64_t A336927_sigma(uint64_t m)
{
    uint64_t result = 1, p;
    for (p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                term += pw;
            }
            result *= term;
        }
    }
    if (m > 1) result *= (m + 1);
    return result;
}

static uint32_t *A336927_ids = 0;
static uint64_t A336927_cnt = 0, A336927_cap = 0;
static uint64_t *A336927_keys = 0;
static uint64_t A336927_np = 0, A336927_pcap = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A336927_cap) {
        uint64_t nc = A336927_cap ? A336927_cap : 1024;
        while (nc < n) nc *= 2;
        A336927_ids = (uint32_t *)realloc(A336927_ids, nc * sizeof(uint32_t));
        A336927_cap = nc;
    }
    while (A336927_cnt < n) {
        uint64_t m = A336927_cnt + 1;
        uint64_t s = A336927_sigma(m);
        uint64_t x = A336927_down(s);
        uint64_t y = A336927_up(s);
        uint64_t key = (x << 32) ^ y;
        uint64_t i;
        for (i = 0; i < A336927_np; i++)
            if (A336927_keys[i] == key) break;
        if (i == A336927_np) {
            if (A336927_np == A336927_pcap) {
                A336927_pcap = A336927_pcap ? A336927_pcap * 2 : 256;
                A336927_keys = (uint64_t *)realloc(A336927_keys, A336927_pcap * sizeof(uint64_t));
            }
            A336927_keys[i] = key;
            A336927_np++;
        }
        A336927_ids[A336927_cnt] = (uint32_t)(i + 1);
        A336927_cnt++;
    }
    return (seq_t)A336927_ids[n - 1];
}
