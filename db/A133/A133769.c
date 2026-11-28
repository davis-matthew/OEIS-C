/*
 * A133769  An example of a sequence composed of two twelve tone substitutions
 *          and two binary sequences: c(n) = bn1(n)*a(n) + bn2(n)*b(n) The
 *          resulting sequence is a substitution on 24 tones and zero: 25
 *          tones total. Here a(n)=b(n) have been eliminated from the 12 tone
 *          substitutions.
 * https://oeis.org/A133769
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned
 * Formula:   c(n) = bn1(n)*a(n) + bn2(n)*b(n), where (a(n), b(n)) is the n-th
 *            pair (A133270(p), A133269(p)) with A133270(p) <> A133269(p),
 *            taken in order of p. bn1(n) = A004001(n) mod 2 and bn2(n) =
 *            A005229(n) mod 2. A133270 (minor 7th fractal): T(1) = 1, T(p) =
 *            (T(k) - 1 + off) mod 12 + 1 with k = ceil(p/4)....
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *X_h[2] = {0, 0};
static uint64_t X_hdone[2] = {0, 0};

static uint64_t X_hof(int w, uint64_t n)
{
    if (X_hdone[w] < n) {
        uint64_t *p = (uint64_t *)realloc(X_h[w], (size_t)(n + 3) * sizeof(uint64_t));
        if (!p) return 0;
        X_h[w] = p;
        if (X_hdone[w] < 2) {
            X_h[w][0] = 0; X_h[w][1] = 1; X_h[w][2] = 1;
            X_hdone[w] = 2;
        }
        for (uint64_t i = X_hdone[w] + 1; i <= n; i++) {
            uint64_t t = (w == 0) ? X_h[w][i - 1] : X_h[w][i - 2];
            X_h[w][i] = X_h[w][t] + X_h[w][i - t];
        }
        X_hdone[w] = n;
    }
    return X_h[w][n];
}

static unsigned X_minor_tone(unsigned root, unsigned j)
{
    unsigned off;
    if (j == 0) off = 0;
    else if (j == 1) off = (root >= 10) ? 5 : 3;
    else if (j == 2) off = 7;
    else off = 10;
    return (root - 1 + off) % 12 + 1;
}

static unsigned X_major_tone(unsigned root, unsigned j)
{
    unsigned off;
    if (j == 0) off = 0;
    else if (j == 1) off = 4;
    else if (j == 2) off = 7;
    else off = 11;
    return (root - 1 + off) % 12 + 1;
}

static uint8_t *X_A = 0, *X_B = 0;
static uint64_t X_cap = 0, X_P = 0;
static uint8_t *X_FA = 0, *X_FB = 0;
static uint64_t X_fcap = 0, X_m = 0;

static void X_extend(uint64_t n)
{
    while (X_m < n) {
        uint64_t p = ++X_P;
        if (p + 2 > X_cap) {
            uint64_t nc = 2 * X_cap + 16;
            while (nc < p + 2) nc *= 2;
            X_A = (uint8_t *)realloc(X_A, (size_t)nc);
            X_B = (uint8_t *)realloc(X_B, (size_t)nc);
            X_cap = nc;
        }
        unsigned av, bv;
        if (p == 1) {
            av = 1; bv = 1;
        } else {
            uint64_t k = (p + 3) / 4;
            unsigned j = (unsigned)((p - 1) % 4);
            av = X_minor_tone(X_A[k], j);
            bv = X_major_tone(X_B[k], j);
        }
        X_A[p] = (uint8_t)av;
        X_B[p] = (uint8_t)bv;
        if (av != bv) {
            if (X_m + 2 > X_fcap) {
                X_fcap = 2 * X_fcap + 16;
                X_FA = (uint8_t *)realloc(X_FA, (size_t)X_fcap);
                X_FB = (uint8_t *)realloc(X_FB, (size_t)X_fcap);
            }
            X_m++;
            X_FA[X_m] = (uint8_t)av;
            X_FB[X_m] = (uint8_t)bv;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    X_extend(n);
    seq_t r = 0;
    if (X_hof(0, n) & 1) r += (seq_t)X_FA[n];
    if (X_hof(1, n) & 1) r += (seq_t)X_FB[n];
    return r;
}
