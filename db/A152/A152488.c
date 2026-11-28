/*
 * A152488  Sums of rows of the triangle in A152487.
 * https://oeis.org/A152488
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A152487(n,k), where A152487(n,k) is the
 *            Levenshtein distance between the binary representations of n and
 *            k
 * Range:     u8 n <= 79, u16 n <= 1023, u32 n <= 1023, u64 n <= 1023,
 *            u128 n <= 1023, big any n
 * Validated: full, pass, 1024 terms through n = 1023 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static int A152488_bitlen(uint64_t x)
{
    int len = 0;
    do { len++; x >>= 1; } while (x);
    return len;
}

static int A152488_lev(uint64_t a, uint64_t b)
{
    int lenA = A152488_bitlen(a);
    int lenB = A152488_bitlen(b);
    uint8_t bitsA[64], bitsB[64];
    int prev[65], cur[65];
    for (int i = 0; i < lenA; ++i) bitsA[i] = (a >> (lenA - 1 - i)) & 1;
    for (int i = 0; i < lenB; ++i) bitsB[i] = (b >> (lenB - 1 - i)) & 1;
    for (int j = 0; j <= lenB; ++j) prev[j] = j;
    for (int i = 1; i <= lenA; ++i) {
        cur[0] = i;
        for (int j = 1; j <= lenB; ++j) {
            int cost = (bitsA[i-1] == bitsB[j-1]) ? 0 : 1;
            int best = prev[j] + 1;
            if (cur[j-1] + 1 < best) best = cur[j-1] + 1;
            if (prev[j-1] + cost < best) best = prev[j-1] + cost;
            cur[j] = best;
        }
        for (int j = 0; j <= lenB; ++j) prev[j] = cur[j];
    }
    return prev[lenB];
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (uint64_t k = 0; k <= (uint64_t)n; ++k)
        sum += (seq_t)A152488_lev((uint64_t)n, k);
    return sum;
}
