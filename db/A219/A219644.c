/*
 * A219644  Run lengths in A219642.
 * https://oeis.org/A219644
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A219643(n+1) - A219643(n), where A219643(k) is the least
 *            i with A219642(i) = k, and A219642(0) = 0, A219642(i) = 1 +
 *            A219642(i - z(i)), z(i) = number of terms in the Zeckendorf
 *            expansion of i. Computed by an incremental scan that records
 *            first occurrences
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned *A219644_f = 0;
static size_t A219644_fcap = 0;
static uint64_t A219644_i = 0;
static uint64_t *A219644_first = 0;
static size_t A219644_fcap2 = 0;
static size_t A219644_nfirst = 0;
static uint64_t A219644_fib[100];
static int A219644_nfib = 0;

static unsigned A219644_zc(uint64_t m)
{
    unsigned c = 0;
    int k = A219644_nfib - 1;
    while (m > 0) {
        while (A219644_fib[k] > m) k--;
        m -= A219644_fib[k];
        c++;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (A219644_nfib == 0) {
        A219644_fib[0] = 1;
        A219644_fib[1] = 2;
        int k = 2;
        while (k < 92 && A219644_fib[k - 1] <= UINT64_MAX - A219644_fib[k - 2]) {
            A219644_fib[k] = A219644_fib[k - 1] + A219644_fib[k - 2];
            k++;
        }
        A219644_nfib = k;
        A219644_fcap = 1024;
        A219644_f = (unsigned *)malloc(A219644_fcap * sizeof(unsigned));
        A219644_fcap2 = 256;
        A219644_first = (uint64_t *)malloc(A219644_fcap2 * sizeof(uint64_t));
        A219644_f[0] = 0;
        A219644_first[0] = 0;
        A219644_nfirst = 1;
        A219644_i = 0;
    }
    while (A219644_nfirst <= (size_t)n + 1) {
        uint64_t i = A219644_i + 1;
        if ((size_t)i >= A219644_fcap) {
            A219644_fcap *= 2;
            A219644_f = (unsigned *)realloc(A219644_f, A219644_fcap * sizeof(unsigned));
        }
        unsigned z = A219644_zc(i);
        unsigned v = 1 + A219644_f[i - z];
        A219644_f[i] = v;
        A219644_i = i;
        if ((size_t)v == A219644_nfirst) {
            if (A219644_nfirst >= A219644_fcap2) {
                A219644_fcap2 *= 2;
                A219644_first = (uint64_t *)realloc(A219644_first, A219644_fcap2 * sizeof(uint64_t));
            }
            A219644_first[A219644_nfirst++] = i;
        }
    }
    return (seq_t)(A219644_first[n + 1] - A219644_first[n]);
}
