/*
 * A195307  Where records occur in A129308 and also in A195155.
 * https://oeis.org/A195307
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search -- a(n) = n-th position where A129308(k) (number of
 *            k with k*(k+1) | m) sets a new record; A195155(m) = A129308(m) +
 *            1, so the records coincide. Beyond m = 12 records are searched
 *            among multiples of 12
 * Range:     u8 n <= 6, u16 n <= 15, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define A195307_SEG (1u << 20)
#define A195307_CAP 128

static uint16_t A195307_cnt[A195307_SEG];
static uint64_t A195307_terms[A195307_CAP];
static int A195307_nterms = 0;
static int A195307_init = 0;
static uint64_t A195307_nextj = 1;
static unsigned A195307_max = 0;

static uint64_t A195307_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A195307_extend(int want)
{
    if (!A195307_init) {
        A195307_init = 1;
        unsigned best = 0;
        bool first = true;
        for (uint64_t n = 1; n < 12; ++n) {
            unsigned c = 0;
            for (uint64_t k = 1; k * (k + 1) <= n; ++k)
                if (n % (k * (k + 1)) == 0) ++c;
            if (first || c > best) {
                first = false;
                best = c;
                A195307_terms[A195307_nterms++] = n;
            }
        }
        A195307_max = best;
    }
    while (A195307_nterms < want && A195307_nterms < A195307_CAP) {
        uint64_t lo = A195307_nextj;
        uint64_t hi = lo + A195307_SEG;
        uint64_t nmax = 12 * (hi - 1);
        for (uint32_t i = 0; i < A195307_SEG; ++i) A195307_cnt[i] = 0;
        for (uint64_t k = 1;; ++k) {
            uint64_t o = k * (k + 1);
            if (o > nmax) break;
            uint64_t s = o / A195307_gcd(o, 12);
            uint64_t j = ((lo + s - 1) / s) * s;
            for (; j < hi; j += s) A195307_cnt[j - lo]++;
        }
        for (uint64_t j = lo; j < hi; ++j) {
            unsigned c = A195307_cnt[j - lo];
            if (c > A195307_max) {
                A195307_max = c;
                if (A195307_nterms < A195307_CAP)
                    A195307_terms[A195307_nterms++] = 12 * j;
            }
        }
        A195307_nextj = hi;
    }
}

seq_t a(idx_t n)
{
    if (n < 1 || n > A195307_CAP) return 0;
    if ((int)n > A195307_nterms) A195307_extend((int)n);
    return (seq_t)A195307_terms[n - 1];
}
