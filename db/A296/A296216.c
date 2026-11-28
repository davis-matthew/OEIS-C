/*
 * A296216  Decimal expansion of the limiting ratio of terms in A296215.
 * https://oeis.org/A296216
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, cons
 * Formula:   a(n) = n-th decimal digit of lim_{k->inf}
 *            A296215(k)/A296215(k-1), computed by running the A296215
 *            recurrence a(k) = Sum_{i=1..k-1} a(i)*b(k-1-i), a(0)=1, a(1)=3,
 *            b(0)=2 (b = complement of a) with bignums to depth N and
 *            long-dividing a(N) by a(N-1)
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A296216_N 800
#define A296216_L 64
#define A296216_DIG 300

static uint32_t A296216_a[A296216_N + 1][A296216_L];
static uint64_t A296216_as[A296216_N + 1];
static uint64_t A296216_b[A296216_N + 2];
static unsigned char A296216_dg[A296216_DIG + 1];
static bool A296216_ready = false;

static void A296216_muladd(uint32_t *acc, const uint32_t *x, uint64_t m)
{
    uint64_t carry = 0;
    for (int j = 0; j < A296216_L; j++) {
        uint64_t t = (uint64_t)acc[j] + (uint64_t)x[j] * m + carry;
        acc[j] = (uint32_t)t;
        carry = t >> 32;
    }
}

static int A296216_cmp(const uint32_t *x, const uint32_t *y)
{
    for (int j = A296216_L - 1; j >= 0; j--) {
        if (x[j] != y[j]) return x[j] > y[j] ? 1 : -1;
    }
    return 0;
}

static void A296216_sub(uint32_t *x, const uint32_t *y)
{
    int64_t borrow = 0;
    for (int j = 0; j < A296216_L; j++) {
        int64_t t = (int64_t)x[j] - (int64_t)y[j] - borrow;
        if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        x[j] = (uint32_t)t;
    }
}

static void A296216_mul_small(uint32_t *x, uint32_t m)
{
    uint64_t carry = 0;
    for (int j = 0; j < A296216_L; j++) {
        uint64_t t = (uint64_t)x[j] * m + carry;
        x[j] = (uint32_t)t;
        carry = t >> 32;
    }
}

static void A296216_init(void)
{
    const uint64_t BIG = ((uint64_t)1) << 62;
    int j, k;
    for (k = 0; k <= A296216_N; k++)
        for (j = 0; j < A296216_L; j++) A296216_a[k][j] = 0;
    A296216_a[0][0] = 1; A296216_as[0] = 1;
    A296216_a[1][0] = 3; A296216_as[1] = 3;
    A296216_b[0] = 2;
    size_t blen = 1;
    uint64_t cand = 3;
    size_t aidx = 0;
    for (k = 2; k <= A296216_N; k++) {
        /* generate b[0..k-2] */
        while (blen <= (size_t)(k - 2)) {
            for (;;) {
                while (aidx < (size_t)k && A296216_as[aidx] < cand) aidx++;
                if (aidx < (size_t)k && A296216_as[aidx] == cand) cand++;
                else break;
            }
            A296216_b[blen++] = cand;
            cand++;
        }
        uint32_t *acc = A296216_a[k];
        for (int i = 1; i < k; i++)
            A296216_muladd(acc, A296216_a[i], A296216_b[k - 1 - i]);
        /* small value */
        {
            int top = A296216_L - 1;
            while (top > 0 && acc[top] == 0) top--;
            uint64_t v;
            if (top >= 2) v = BIG;
            else {
                v = (uint64_t)acc[0] | ((top >= 1) ? ((uint64_t)acc[1] << 32) : 0);
                if (v > BIG) v = BIG;
            }
            A296216_as[k] = v;
        }
    }
    /* long division digits of a[N] / a[N-1] */
    uint32_t r[A296216_L];
    for (j = 0; j < A296216_L; j++) r[j] = A296216_a[A296216_N][j];
    const uint32_t *d = A296216_a[A296216_N - 1];
    for (int t = 1; t <= A296216_DIG; t++) {
        int q = 0;
        while (A296216_cmp(r, d) >= 0) { A296216_sub(r, d); q++; }
        A296216_dg[t] = (unsigned char)q;
        A296216_mul_small(r, 10);
    }
    A296216_ready = true;
}

seq_t a(idx_t n)
{
    if (!A296216_ready) A296216_init();
    if (n < 1 || n > A296216_DIG) return (seq_t)0;
    return (seq_t)A296216_dg[(size_t)n];
}
