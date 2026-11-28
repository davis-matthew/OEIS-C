/*
 * A278535  a(n) = A046523(A253565(n)).
 * https://oeis.org/A278535
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046523(A253565(n)); the exponent vector of A253565(n) is
 *            tracked from the binary digits of n, sorted in descending order,
 *            and assigned to the primes 2, 3, 5,
 * Range:     u8 n <= 212, u16 n <= 3436, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A046523_NP 72

static uint32_t A046523_pr[A046523_NP];
static bool A046523_ready = false;

static void A046523_init(void)
{
    int cnt = 0;
    uint32_t c = 2;
    while (cnt < A046523_NP) {
        bool ok = true;
        for (int i = 0; i < cnt; ++i) {
            if (A046523_pr[i] * A046523_pr[i] > c) break;
            if (c % A046523_pr[i] == 0) { ok = false; break; }
        }
        if (ok) A046523_pr[cnt++] = c;
        ++c;
    }
    A046523_ready = true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (!A046523_ready) A046523_init();

    int e[A046523_NP];
    for (int i = 0; i < A046523_NP; ++i) e[i] = 0;

    int top = 63;
    while (!((n >> top) & 1)) --top;

    int g = 0;
    e[0] = 1;
    for (int b = top - 1; b >= 0; --b) {
        if ((n >> b) & 1) {
            e[g]++;
        } else {
            e[g]--;
            e[g + 1]++;
            g++;
        }
    }

    /* sort exponents descending (insertion sort) */
    for (int i = 1; i <= g; ++i) {
        int v = e[i];
        int j = i - 1;
        while (j >= 0 && e[j] < v) { e[j + 1] = e[j]; --j; }
        e[j + 1] = v;
    }

    seq_t result = (seq_t)1;
    for (int i = 0; i <= g; ++i) {
        for (int k = 0; k < e[i]; ++k)
            result *= (seq_t)A046523_pr[i];
    }
    return result;
}
