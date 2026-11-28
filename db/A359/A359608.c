/*
 * A359608  Indices at which A358777 attains a new value.
 * https://oeis.org/A359608
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2)=2; for n>2, a(n) = n-th number m of the form
 *            3^e1*5^e2*7^e3*... (e1>=e2>=...) at which A358777(m) takes a
 *            value not seen before (seen so far: 1, 0). Computed by
 *            enumerating such numbers in increasing order (sieve-like search)
 *            and evaluating A358777 by prime-signature divisor recursio...
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: full, pass, 55 terms through n = 55 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef unsigned __int128 u128_t;

static const unsigned odd_primes_359608[30] = {
    3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,
    59,61,67,71,73,79,83,89,97,101,103,107,109,113,127
};

#define SIGK_MAX 32
#define HCAP (1u << 16)

typedef struct {
    uint8_t key[SIGK_MAX];
    int k;
    int used;
    long long val;
} sig_entry_t;

static sig_entry_t *sig_tab = NULL;

static unsigned sig_hash(const uint8_t *e, int k)
{
    unsigned h = 2166136261u;
    for (int i = 0; i < k; ++i) { h ^= e[i]; h *= 16777619u; }
    h ^= (unsigned)k * 0x9e3779b1u;
    return h;
}

/* A358777 at the least odd number with signature e (descending, nonzero) */
static long long sig_value(const uint8_t *e, int k)
{
    if (k == 0) return 1;
    if (!sig_tab) {
        sig_tab = (sig_entry_t *)calloc(HCAP, sizeof(sig_entry_t));
        if (!sig_tab) exit(EXIT_FAILURE);
    }
    unsigned h = sig_hash(e, k) & (HCAP - 1);
    unsigned probes = 0;
    while (sig_tab[h].used && probes < HCAP) {
        if (sig_tab[h].k == k && memcmp(sig_tab[h].key, e, (size_t)k) == 0)
            return sig_tab[h].val;
        h = (h + 1) & (HCAP - 1);
        ++probes;
    }

    int f[SIGK_MAX];
    for (int i = 0; i < k; ++i) f[i] = 0;
    long long sum = 0;
    for (;;) {
        int rem = 0;
        for (int i = 0; i < k; ++i) rem += (int)e[i] - f[i];
        if (rem > 0 && (rem % 2) == 0) {
            uint8_t sub[SIGK_MAX];
            int m = 0;
            for (int i = 0; i < k; ++i)
                if (f[i] > 0) sub[m++] = (uint8_t)f[i];
            for (int i = 1; i < m; ++i) {
                uint8_t t = sub[i];
                int j = i - 1;
                while (j >= 0 && sub[j] < t) { sub[j + 1] = sub[j]; --j; }
                sub[j + 1] = t;
            }
            sum += sig_value(sub, m);
        }
        int i = 0;
        while (i < k && f[i] == (int)e[i]) { f[i] = 0; ++i; }
        if (i == k) break;
        f[i]++;
    }
    long long res = -sum;

    /* store (re-probe since recursion may have changed table) */
    h = sig_hash(e, k) & (HCAP - 1);
    probes = 0;
    while (sig_tab[h].used && probes < HCAP) {
        h = (h + 1) & (HCAP - 1);
        ++probes;
    }
    if (!sig_tab[h].used) {
        sig_tab[h].used = 1;
        sig_tab[h].k = k;
        memcpy(sig_tab[h].key, e, (size_t)k);
        sig_tab[h].val = res;
    }
    return res;
}

static u128_t *gen_list = NULL;
static size_t gen_len = 0, gen_cap = 0;

static void gen_push(u128_t v)
{
    if (gen_len == gen_cap) {
        gen_cap = gen_cap ? gen_cap * 2 : 1024;
        gen_list = (u128_t *)realloc(gen_list, gen_cap * sizeof(u128_t));
        if (!gen_list) exit(EXIT_FAILURE);
    }
    gen_list[gen_len++] = v;
}

static void gen_dfs(int idx, int maxexp, u128_t cur, u128_t limit)
{
    if (idx >= 30) return;
    u128_t c = cur;
    for (int e = 1; e <= maxexp; ++e) {
        c *= odd_primes_359608[idx];
        if (c > limit) break;
        gen_push(c);
        gen_dfs(idx + 1, e, c, limit);
    }
}

static int cmp_u128(const void *x, const void *y)
{
    u128_t a1 = *(const u128_t *)x, b1 = *(const u128_t *)y;
    return a1 < b1 ? -1 : (a1 > b1 ? 1 : 0);
}

static u128_t *terms359608 = NULL;
static size_t nterms359608 = 0;
static u128_t cur_limit359608 = 0;

static void rebuild(u128_t limit)
{
    gen_len = 0;
    gen_dfs(0, 120, 1, limit);
    qsort(gen_list, gen_len, sizeof(u128_t), cmp_u128);

    free(terms359608);
    terms359608 = (u128_t *)malloc((gen_len + 3) * sizeof(u128_t));
    long long *seen = (long long *)malloc((gen_len + 3) * sizeof(long long));
    if (!terms359608 || !seen) exit(EXIT_FAILURE);
    size_t ns = 0;
    nterms359608 = 0;
    terms359608[nterms359608++] = 1;
    terms359608[nterms359608++] = 2;
    seen[ns++] = 1;
    seen[ns++] = 0;

    for (size_t t = 0; t < gen_len; ++t) {
        u128_t v = gen_list[t];
        uint8_t e[SIGK_MAX];
        int k = 0;
        u128_t m = v;
        for (int i = 0; i < 30 && m > 1; ++i) {
            int c = 0;
            while (m % odd_primes_359608[i] == 0) { m /= odd_primes_359608[i]; ++c; }
            if (c) e[k++] = (uint8_t)c;
        }
        long long val = sig_value(e, k);
        bool found = false;
        for (size_t s = 0; s < ns; ++s)
            if (seen[s] == val) { found = true; break; }
        if (!found) {
            seen[ns++] = val;
            terms359608[nterms359608++] = v;
        }
    }
    free(seen);
    cur_limit359608 = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (cur_limit359608 == 0) rebuild((u128_t)1 << 20);
    while (nterms359608 < (size_t)n && cur_limit359608 < ((u128_t)1 << 110))
        rebuild(cur_limit359608 * 64);
    if (nterms359608 < (size_t)n) return 0;
    u128_t v = terms359608[n - 1];
    seq_t r = 0;
    for (int b = 127; b >= 0; --b) {
        r = r * 2;
        if ((v >> b) & 1) r = r + 1;
    }
    return r;
}
