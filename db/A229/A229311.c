/*
 * A229311  Primitive numbers in A229307.
 * https://oeis.org/A229311
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k in A229307 (numbers k with A031971(2k) != k mod
 *            2k) having no proper divisor in A229307; computed by search
 * Range:     u8 n <= 5, u16 n <= 35, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: full, pass, 67 terms through n = 67 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A229311_pm(uint64_t b, uint64_t e, uint64_t q)
{
    unsigned __int128 r = 1 % q, bb = b % q;
    while (e) {
        if (e & 1) r = (r * bb) % q;
        bb = (bb * bb) % q;
        e >>= 1;
    }
    return (uint64_t)r;
}

/* returns 1 if k is in A229307 */
static int A229311_test(uint64_t k)
{
    uint64_t m = 2 * k;
    uint64_t rem = m;
    for (uint64_t p = 2; rem > 1; ) {
        if (p * p > rem) p = rem;
        if (rem % p == 0) {
            uint64_t q = 1;
            int a = 0;
            while (rem % p == 0) { rem /= p; q *= p; a++; }
            uint64_t T;
            if (a == 1 && p != 2) {
                T = ((m % (p - 1)) == 0) ? p - 1 : 0;
            } else {
                T = 0;
                for (uint64_t j = 1; j < q; ++j)
                    T = (T + A229311_pm(j, m, q)) % q;
            }
            uint64_t S = (uint64_t)((((unsigned __int128)((m / q) % q)) * T) % q);
            if (S != k % q) return 1;
        }
        if (rem == 1) break;
        p += (p == 2) ? 1 : 2;
    }
    return 0;
}

static uint64_t *A229311_mem = 0;      /* all members of A229307 found */
static size_t A229311_mcnt = 0, A229311_mcap = 0;
static uint64_t *A229311_prim = 0;     /* primitive ones */
static size_t A229311_pcnt = 0, A229311_pcap = 0;
static uint64_t A229311_next = 1;

seq_t a(idx_t n)
{
    while (A229311_pcnt < (size_t)n) {
        uint64_t k = A229311_next++;
        if (!A229311_test(k)) continue;
        int prim = 1;
        for (size_t i = 0; i < A229311_mcnt; i++) {
            if (k % A229311_mem[i] == 0) { prim = 0; break; }
        }
        if (A229311_mcnt == A229311_mcap) {
            A229311_mcap = A229311_mcap ? A229311_mcap * 2 : 1024;
            A229311_mem = (uint64_t *)realloc(A229311_mem, A229311_mcap * sizeof(uint64_t));
        }
        A229311_mem[A229311_mcnt++] = k;
        if (prim) {
            if (A229311_pcnt == A229311_pcap) {
                A229311_pcap = A229311_pcap ? A229311_pcap * 2 : 1024;
                A229311_prim = (uint64_t *)realloc(A229311_prim, A229311_pcap * sizeof(uint64_t));
            }
            A229311_prim[A229311_pcnt++] = k;
        }
    }
    return (seq_t)A229311_prim[n - 1];
}
