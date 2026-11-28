/*
 * A144807  Decimal expansion of the constant 3.0843510490691899023356932...
 *          arising in A144783.
 * https://oeis.org/A144807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  cons, nonn
 * Formula:   c = lim_{k->oo} (a_k - 1/2)^(1/2^k), where a_1 = 10, a_{k+1} =
 *            a_k^2 - a_k + 1 (A144783). With x_k = 2*a_k - 1 (x_1 = 19,
 *            x_{k+1} = (x_k^2 + 1)/2), c = (x_k/2)^(1/2^k). a(n) = n-th
 *            decimal digit of c, found with exact fixed-point integer square
 *            roots
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static unsigned char *A144807_dig = NULL;
static unsigned long long A144807_cap = 0;

/* r (size la+lb, zeroed by caller) = a * b */
static void A144807_mul(const uint32_t *x, size_t la, const uint32_t *y, size_t lb, uint32_t *r)
{
    for (size_t i = 0; i < la; i++)
    {
        uint64_t c = 0, xi = x[i];
        for (size_t j = 0; j < lb; j++)
        {
            uint64_t t = xi * y[j] + r[i + j] + c;
            r[i + j] = (uint32_t)t;
            c = t >> 32;
        }
        size_t k = i + lb;
        while (c)
        {
            uint64_t t = (uint64_t)r[k] + c;
            r[k] = (uint32_t)t;
            c = t >> 32;
            k++;
        }
    }
}

/* res (size lw/2+2, output) = floor(sqrt(w)) */
static void A144807_isqrt(const uint32_t *w, size_t lw, uint32_t *res, size_t L)
{
    uint32_t *rem = (uint32_t *)calloc(L, sizeof(uint32_t));
    uint32_t *trial = (uint32_t *)calloc(L, sizeof(uint32_t));
    memset(res, 0, L * sizeof(uint32_t));
    size_t half = lw * 16;
    for (size_t i = half; i-- > 0;)
    {
        uint32_t bits = (w[(2 * i) / 32] >> ((2 * i) % 32)) & 3u;
        size_t done = half - i;
        size_t al = done / 32 + 2;
        if (al > L)
            al = L;
        uint32_t c = bits;
        for (size_t j = 0; j < al; j++)
        {
            uint32_t nv = (rem[j] << 2) | c;
            c = rem[j] >> 30;
            rem[j] = nv;
        }
        c = 1;
        for (size_t j = 0; j < al; j++)
        {
            trial[j] = (res[j] << 2) | c;
            c = res[j] >> 30;
        }
        int ge = 1;
        for (size_t j = al; j-- > 0;)
        {
            if (rem[j] != trial[j])
            {
                ge = rem[j] > trial[j];
                break;
            }
        }
        if (ge)
        {
            uint64_t br = 0;
            for (size_t j = 0; j < al; j++)
            {
                uint64_t t = (uint64_t)rem[j] - trial[j] - br;
                rem[j] = (uint32_t)t;
                br = (t >> 63) & 1u;
            }
        }
        c = (uint32_t)ge;
        for (size_t j = 0; j < al; j++)
        {
            uint32_t nv = (res[j] << 1) | c;
            c = res[j] >> 31;
            res[j] = nv;
        }
    }
    free(rem);
    free(trial);
}

static int A144807_build(unsigned long long P)
{
    unsigned long long F = (P + 30) * 3322ULL / 1000ULL + 64;
    size_t FL = (size_t)((F + 31) / 32);
    F = (unsigned long long)FL * 32;

    unsigned k = 1;
    while ((978ULL << k) < 1000ULL * (P + 30))
        k++;

    /* x = x_k */
    size_t lx = 1;
    uint32_t *x = (uint32_t *)calloc(1, sizeof(uint32_t));
    if (!x)
        return 0;
    x[0] = 19;
    for (unsigned j = 1; j < k; j++)
    {
        size_t ls = 2 * lx + 1;
        uint32_t *s = (uint32_t *)calloc(ls, sizeof(uint32_t));
        if (!s)
        {
            free(x);
            return 0;
        }
        A144807_mul(x, lx, x, lx, s);
        /* +1 */
        size_t q = 0;
        while (++s[q] == 0)
            q++;
        /* >>1 */
        for (size_t t = 0; t < ls; t++)
            s[t] = (s[t] >> 1) | (t + 1 < ls ? (s[t + 1] << 31) : 0u);
        while (ls > 1 && s[ls - 1] == 0)
            ls--;
        free(x);
        x = s;
        lx = ls;
    }

    /* v = x * 2^F / 2 */
    size_t lv = lx + FL;
    uint32_t *v = (uint32_t *)calloc(lv, sizeof(uint32_t));
    if (!v)
    {
        free(x);
        return 0;
    }
    for (size_t t = 0; t < lx; t++)
        v[FL + t] = x[t];
    for (size_t t = 0; t < lv; t++)
        v[t] = (v[t] >> 1) | (t + 1 < lv ? (v[t + 1] << 31) : 0u);
    free(x);

    for (unsigned j = 0; j < k; j++)
    {
        while (lv > 1 && v[lv - 1] == 0)
            lv--;
        size_t lw = lv + FL;
        uint32_t *w = (uint32_t *)calloc(lw, sizeof(uint32_t));
        size_t L = lw / 2 + 2;
        uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
        if (!w || !r)
        {
            free(w);
            free(r);
            free(v);
            return 0;
        }
        for (size_t t = 0; t < lv; t++)
            w[FL + t] = v[t];
        A144807_isqrt(w, lw, r, L);
        free(w);
        free(v);
        v = r;
        lv = L;
    }

    unsigned char *d = (unsigned char *)malloc((size_t)P + 2);
    if (!d)
    {
        free(v);
        return 0;
    }
    d[0] = (unsigned char)(FL < lv ? v[FL] : 0);
    for (unsigned long long i = 1; i <= P; i++)
    {
        uint64_t c = 0;
        for (size_t t = 0; t < FL; t++)
        {
            uint64_t tt = (uint64_t)v[t] * 10u + c;
            v[t] = (uint32_t)tt;
            c = tt >> 32;
        }
        d[i] = (unsigned char)c;
    }
    free(v);
    if (A144807_dig)
        free(A144807_dig);
    A144807_dig = d;
    A144807_cap = P - 10;
    return 1;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    unsigned long long nn = (unsigned long long)n;
    if (A144807_dig == NULL || nn > A144807_cap)
    {
        unsigned long long P = nn + nn / 2 + 50;
        if (!A144807_build(P))
            return (seq_t)0;
    }
    return (seq_t)A144807_dig[nn - 1];
}
