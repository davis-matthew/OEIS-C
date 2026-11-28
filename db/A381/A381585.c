/*
 * A381585  Starts of runs of 5 consecutive integers that are all terms in
 *          A381581.
 * https://oeis.org/A381585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that k, k+1, k+2, k+3, k+4 are all in
 *            A381581, i.e. A291711(k+j) divides k+j for j = 0..4. Found by a
 *            search: k is split into a high greedy part (coins F(2i) >=
 *            F(24)) and a low part r < F(24). Over each interval where the
 *            high digits stay fixed, the low values r with A291711(k...
 * Range:     u8 none, u16 none, u32 n <= 73, u64 n <= 130, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 130 terms through n = 130 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define A381585_LT 46368u   /* F(24) */
#define A381585_HM 64
#define A381585_TMX 64

static uint64_t A381585_coins[64];
static int A381585_nc = 0, A381585_hi = 0, A381585_TM = 0;
static int A381585_ready = 0;
static unsigned char A381585_tab[A381585_LT + 8];
static uint32_t A381585_base[A381585_TMX][A381585_HM];
static uint32_t *A381585_bst = NULL;
static uint16_t *A381585_ent = NULL;
static uint64_t A381585_inv[256], A381585_lim[256];
static unsigned A381585_sh[256];
static uint64_t *A381585_found = NULL;
static size_t A381585_nfound = 0, A381585_cap = 0;
static uint64_t A381585_x = 0;

static void A381585_init(void)
{
    if (A381585_ready) return;
    uint64_t f0 = 0, f1 = 1;
    int idx = 1;
    while (idx < 90) {
        uint64_t f2 = f0 + f1;
        f0 = f1; f1 = f2; ++idx;
        if ((idx & 1) == 0) A381585_coins[A381585_nc++] = f1;
    }
    A381585_hi = 0;
    while (A381585_coins[A381585_hi] < A381585_LT) ++A381585_hi;

    A381585_tab[0] = 0;
    {
        int ci = 0;
        for (uint32_t r = 1; r < A381585_LT; ++r) {
            while (ci + 1 < A381585_nc && A381585_coins[ci + 1] <= r) ++ci;
            A381585_tab[r] = (unsigned char)(1 + A381585_tab[r - (uint32_t)A381585_coins[ci]]);
            if (A381585_tab[r] > A381585_TM) A381585_TM = A381585_tab[r];
        }
    }

    uint32_t nb = 0;
    for (int t = 0; t <= A381585_TM; ++t)
        for (int dh = 0; dh < A381585_HM; ++dh) {
            A381585_base[t][dh] = nb;
            nb += (uint32_t)(t + dh);
        }
    A381585_bst = (uint32_t *)calloc((size_t)nb + 1, sizeof(uint32_t));
    uint32_t *pos = (uint32_t *)calloc((size_t)nb + 1, sizeof(uint32_t));
    for (uint32_t r = 0; r < A381585_LT; ++r) {
        int t = A381585_tab[r];
        for (int dh = 0; dh < A381585_HM; ++dh) {
            uint32_t m = (uint32_t)(t + dh);
            if (m == 0) continue;
            A381585_bst[A381585_base[t][dh] + r % m + 1]++;
        }
    }
    for (uint32_t b = 0; b < nb; ++b) A381585_bst[b + 1] += A381585_bst[b];
    A381585_ent = (uint16_t *)malloc(((size_t)A381585_bst[nb] + 1) * sizeof(uint16_t));
    for (uint32_t b = 0; b <= nb; ++b) pos[b] = A381585_bst[b];
    for (uint32_t r = 0; r < A381585_LT; ++r) {
        int t = A381585_tab[r];
        for (int dh = 0; dh < A381585_HM; ++dh) {
            uint32_t m = (uint32_t)(t + dh);
            if (m == 0) continue;
            A381585_ent[pos[A381585_base[t][dh] + r % m]++] = (uint16_t)r;
        }
    }
    free(pos);

    for (unsigned s = 1; s < 256; ++s) {
        unsigned sa = 0, o = s;
        while ((o & 1) == 0) { o >>= 1; ++sa; }
        uint64_t x = o;
        for (int i = 0; i < 6; ++i) x *= 2 - (uint64_t)o * x;
        A381585_inv[s] = x;
        A381585_lim[s] = UINT64_MAX / o;
        A381585_sh[s] = sa;
    }
    A381585_ready = 1;
}

static int A381585_isdiv(uint64_t k, uint64_t s)
{
    if (s == 0) return 0;
    if (s < 256) {
        unsigned sa = A381585_sh[s];
        return ((k & (((uint64_t)1 << sa) - 1)) == 0) &&
               (((k >> sa) * A381585_inv[s]) <= A381585_lim[s]);
    }
    return k % s == 0;
}

static uint64_t A381585_s(uint64_t k)
{
    uint64_t rem = k, cnt = 0;
    for (int i = A381585_nc - 1; i >= A381585_hi; --i) {
        uint64_t c = A381585_coins[i];
        if (c <= rem) { uint64_t q = rem / c; cnt += q; rem -= q * c; }
    }
    return cnt + A381585_tab[rem];
}

static void A381585_push(uint64_t v)
{
    if (A381585_nfound == A381585_cap) {
        A381585_cap = A381585_cap ? 2 * A381585_cap : 256;
        A381585_found = (uint64_t *)realloc(A381585_found, A381585_cap * sizeof(uint64_t));
    }
    A381585_found[A381585_nfound++] = v;
}

static void A381585_chunk(void)
{
    uint64_t x = A381585_x;
    uint64_t V = x, h = 0, len = UINT64_MAX;
    for (int i = A381585_nc - 1; i >= A381585_hi; --i) {
        uint64_t c = A381585_coins[i];
        uint64_t q = V / c;
        h += q;
        V -= q * c;
        uint64_t slack = c - V;
        if (slack < len) len = slack;
    }
    uint32_t rem = (uint32_t)V;
    uint64_t H = x - rem;
    uint32_t rend = rem + (uint32_t)len;   /* <= LT */
    size_t first = A381585_nfound;

    if (h < A381585_HM) {
        for (int t = 0; t <= A381585_TM; ++t) {
            uint64_t m = h + (uint64_t)t;
            if (m == 0) continue;
            uint64_t res = (m - H % m) % m;
            uint32_t b = A381585_base[t][h] + (uint32_t)res;
            uint32_t e0 = A381585_bst[b], e1 = A381585_bst[b + 1];
            for (uint32_t e = e0; e < e1; ++e) {
                uint32_t r = A381585_ent[e];
                if (r + 4 >= rend) break;
                if (r < rem) continue;
                uint64_t k = H + r;
                if (A381585_isdiv(k + 1, h + A381585_tab[r + 1]) &&
                    A381585_isdiv(k + 2, h + A381585_tab[r + 2]) &&
                    A381585_isdiv(k + 3, h + A381585_tab[r + 3]) &&
                    A381585_isdiv(k + 4, h + A381585_tab[r + 4]))
                    A381585_push(k);
            }
        }
    } else {
        for (uint32_t r = rem; r + 4 < rend; ++r) {
            uint64_t k = H + r;
            int ok = 1;
            for (int j = 0; j < 5 && ok; ++j)
                ok = A381585_isdiv(k + (uint64_t)j, h + A381585_tab[r + (uint32_t)j]);
            if (ok) A381585_push(k);
        }
    }
    {
        uint32_t lo = rend >= 4 ? rend - 4 : 0;
        if (lo < rem) lo = rem;
        for (uint32_t r = lo; r < rend; ++r) {
            uint64_t k = H + r;
            int ok = 1;
            for (int j = 0; j < 5 && ok; ++j)
                ok = A381585_isdiv(k + (uint64_t)j, A381585_s(k + (uint64_t)j));
            if (ok) A381585_push(k);
        }
    }
    /* sort the terms found in this chunk */
    for (size_t i = first + 1; i < A381585_nfound; ++i) {
        uint64_t v = A381585_found[i];
        size_t j = i;
        while (j > first && A381585_found[j - 1] > v) {
            A381585_found[j] = A381585_found[j - 1];
            --j;
        }
        A381585_found[j] = v;
    }
    A381585_x = x + len;
}

seq_t a(idx_t n)
{
    A381585_init();
    while (A381585_nfound < (size_t)n) A381585_chunk();
    return (seq_t)A381585_found[(size_t)n - 1];
}
