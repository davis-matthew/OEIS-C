/*
 * A359085  Odd numbers k such that A246601(k) > 2*k.
 * https://oeis.org/A359085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search. A246601(k) = sum of divisors d of k with (d & k) == d.
 *            If m's set bits are at least 12 apart, then k = 4095*m is made
 *            of separate blocks of 12 one-bits. Every d*m with d | 4095 is
 *            then a divisor of k and a submask of k, so A246601(k) >=
 *            sigma(4095)*m = 8736*m > 2*k. The code lists these k...
 * Range:     u8 none, u16 n <= 1, u32 n <= 10, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: full, pass, 29 terms through n = 29 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A359085_LIMBITS 40
#define A359085_LIM ((((uint64_t)1) << A359085_LIMBITS) - 1)
#define A359085_SKIPBITS 39
#define A359085_MAX 4096

static uint64_t A359085_list[A359085_MAX];
static int A359085_cnt = -1;
static int A359085_raw = 0;

static int A359085_bitlen(uint64_t x)
{
    int b = 0;
    while (x) { b++; x >>= 1; }
    return b;
}

static void A359085_push(uint64_t v)
{
    if (v > A359085_LIM) return;
    if (A359085_bitlen(v) == A359085_SKIPBITS) return;
    if (A359085_raw < A359085_MAX) A359085_list[A359085_raw++] = v;
}

static void A359085_gen(uint64_t m, int pos)
{
    A359085_push(4095ULL * m);
    for (int q = pos + 12; q < 62; q++) {
        uint64_t nm = m | (((uint64_t)1) << q);
        if (nm > A359085_LIM / 4095ULL) break;
        A359085_gen(nm, q);
    }
}

/* sigma of an odd number n (trial division) */
static uint64_t A359085_sigma_odd(uint64_t n)
{
    uint64_t s = 1;
    for (uint64_t p = 3; p * p <= n; p += 2) {
        if (n % p == 0) {
            uint64_t t = 1, pw = 1;
            while (n % p == 0) {
                n /= p;
                pw *= p;
                t += pw;
            }
            s *= t;
        }
    }
    if (n > 1) s *= (n + 1);
    return s;
}

static void A359085_init(void)
{
    A359085_raw = 0;
    A359085_gen(1, 0);
    for (int e = 2; e <= A359085_LIMBITS; e++) {
        uint64_t N = (((uint64_t)1) << e) - 1;
        if (A359085_sigma_odd(N) > 2 * N) A359085_push(N);
    }
    for (int i = 1; i < A359085_raw; i++) {
        uint64_t v = A359085_list[i];
        int j = i - 1;
        while (j >= 0 && A359085_list[j] > v) {
            A359085_list[j + 1] = A359085_list[j];
            j--;
        }
        A359085_list[j + 1] = v;
    }
    int c = 0;
    for (int i = 0; i < A359085_raw; i++) {
        if (c == 0 || A359085_list[c - 1] != A359085_list[i])
            A359085_list[c++] = A359085_list[i];
    }
    A359085_cnt = c;
}

seq_t a(idx_t n)
{
    if (A359085_cnt < 0) A359085_init();
    if (n == 0 || n > (idx_t)A359085_cnt) return 0;
    return (seq_t)A359085_list[n - 1];
}
