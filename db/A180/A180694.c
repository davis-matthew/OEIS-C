/*
 * A180694  13^a(n) is smallest power of 13 beginning with n.
 * https://oeis.org/A180694
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = least e >= 0 such that the decimal expansion of 13^e starts
 *            with that of n; 13^e is built exactly in base 10^9
 * Range:     u8 n <= 57, u16 n <= 9260, u32 n <= 32699, u64 n <= 32699,
 *            u128 n <= 32699, big any n
 * Validated: full, pass, 32699 terms through n = 32699 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* a(n) = least e >= 0 such that the decimal expansion of B^e starts with that
   of n. One pass computes B^e exactly (base-10^9 limbs) for e = 0, 1, 2, ...
   and records, for every prefix of up to D digits, the first e at which it
   appears; a(n) is read from that table, the pass continuing as needed. D
   grows (and the pass restarts) when a longer n is asked for. (The old code
   compared leading digits without checking that B^e has at least as many
   digits as n, e.g. a(B0) came out 1; per-n exact recomputation was too
   slow for the b-file.) */
#define A180694_B 13

static uint32_t *A180694_L = NULL;          /* B^A180694_e, least significant limb first */
static size_t A180694_len = 0, A180694_cap = 0;
static uint64_t A180694_e = 0;
static uint32_t *A180694_first = NULL;      /* first e + 1 for each prefix value, 0 = not yet */
static unsigned A180694_D = 0;
static uint64_t A180694_pow10D = 1;

static void A180694_reset(unsigned D)
{
    unsigned i;
    free(A180694_L); free(A180694_first);
    A180694_cap = 64; A180694_len = 1;
    A180694_L = (uint32_t *)malloc(A180694_cap * sizeof(uint32_t));
    A180694_pow10D = 1;
    for (i = 0; i < D; i++) A180694_pow10D *= 10;
    A180694_first = (uint32_t *)calloc(A180694_pow10D, sizeof(uint32_t));
    if (!A180694_L || !A180694_first) exit(EXIT_FAILURE);
    A180694_L[0] = 1; A180694_e = 0; A180694_D = D;
}

/* record the prefixes of B^e of lengths 1..D */
static void A180694_record(void)
{
    unsigned char dig[24];
    unsigned nd = 0, i;
    size_t k = A180694_len;
    while (k > 0 && nd < A180694_D) {                    /* top digits */
        uint32_t x = A180694_L[k - 1];
        unsigned char t[9];
        int c = 0, j;
        if (k == A180694_len) { do { t[c++] = (unsigned char)(x % 10); x /= 10; } while (x); }
        else { for (j = 0; j < 9; j++) { t[c++] = (unsigned char)(x % 10); x /= 10; } }
        while (c && nd < A180694_D) dig[nd++] = t[--c];
        k--;
    }
    {
        uint64_t v = 0;
        for (i = 0; i < nd; i++) {
            v = v * 10 + dig[i];
            if (A180694_first[v] == 0) A180694_first[v] = (uint32_t)(A180694_e + 1);
        }
    }
}

static void A180694_step(void)
{
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < A180694_len; i++) {
        uint64_t v = (uint64_t)A180694_L[i] * A180694_B + carry;
        A180694_L[i] = (uint32_t)(v % 1000000000u);
        carry = v / 1000000000u;
    }
    if (carry) {
        if (A180694_len == A180694_cap) {
            A180694_cap *= 2;
            A180694_L = (uint32_t *)realloc(A180694_L, A180694_cap * sizeof(uint32_t));
            if (!A180694_L) exit(EXIT_FAILURE);
        }
        A180694_L[A180694_len++] = (uint32_t)carry;
    }
    A180694_e++;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, t = N;
    unsigned d = 0;
    if (N < 1) return (seq_t)0;
    while (t) { d++; t /= 10; }
    if (d > A180694_D || A180694_L == NULL) { A180694_reset(d > 5 ? d : 5); A180694_record(); }
    while (A180694_first[N] == 0) { A180694_step(); A180694_record(); }
    return (seq_t)(A180694_first[N] - 1);
}
