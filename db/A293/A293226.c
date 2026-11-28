/*
 * A293226  Restricted growth sequence transform of A293225, a filter
 *          combining two products, the other formed from the 1-digits
 *          (A293221) and the other from the 2-digits (A293222) present in the
 *          ternary expansions of proper divisors of n.
 * https://oeis.org/A293226
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = RGS transform of the pair (A293221(n), A293222(n)); the
 *            products are compared via their prime-exponent vectors (counts
 *            of 1-digits and 2-digits by ternary position over proper
 *            divisors), numbering classes 1,2,3,... by first occurrence
 * Range:     u8 n <= 324, u16 n <= 19683, u32 n <= 19683, u64 n <= 19683,
 *            u128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A293226_P 42
#define A293226_S (2 * A293226_P)

static void A293226_sig(idx_t m, uint16_t *s)
{
    idx_t i;
    memset(s, 0, sizeof(uint16_t) * A293226_S);
    for (i = 1; i <= m / i; i++) {
        if (m % i == 0) {
            idx_t j = m / i;
            int t;
            for (t = 0; t < 2; t++) {
                idx_t d = (t == 0) ? i : j;
                unsigned k = 0;
                if (t == 1 && j == i) break;
                if (d >= m) continue;
                while (d != 0) {
                    unsigned dg = (unsigned)(d % 3);
                    if (dg == 1) s[k]++;
                    else if (dg == 2) s[A293226_P + k]++;
                    d /= 3;
                    k++;
                }
            }
        }
    }
}

static uint64_t A293226_hash(const uint16_t *s)
{
    uint64_t h = 1469598103934665603ULL;
    int i;
    for (i = 0; i < A293226_S; i++) {
        h ^= s[i];
        h *= 1099511628211ULL;
    }
    h ^= h >> 29;
    return h;
}

static idx_t *A293226_rgs = 0;
static idx_t A293226_N = 0;

seq_t a(idx_t n)
{
    if (n > A293226_N) {
        idx_t size = 4, m, next = 0;
        idx_t *table;
        uint16_t s1[A293226_S], s2[A293226_S];
        while (size < 2 * n) size <<= 1;
        table = (idx_t *)calloc((size_t)size, sizeof(idx_t));
        free(A293226_rgs);
        A293226_rgs = (idx_t *)calloc((size_t)n + 1, sizeof(idx_t));
        /* table stores representative m; class id kept in A293226_rgs[m] */
        for (m = 1; m <= n; m++) {
            uint64_t h;
            idx_t pos;
            A293226_sig(m, s1);
            h = A293226_hash(s1);
            pos = (idx_t)(h & (uint64_t)(size - 1));
            for (;;) {
                idx_t rep = table[pos];
                if (rep == 0) {
                    table[pos] = m;
                    A293226_rgs[m] = ++next;
                    break;
                }
                A293226_sig(rep, s2);
                if (memcmp(s1, s2, sizeof(uint16_t) * A293226_S) == 0) {
                    A293226_rgs[m] = A293226_rgs[rep];
                    break;
                }
                pos = (pos + 1) & (size - 1);
            }
        }
        free(table);
        A293226_N = n;
    }
    return (seq_t)A293226_rgs[n];
}
