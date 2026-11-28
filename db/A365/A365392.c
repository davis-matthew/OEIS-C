/*
 * A365392  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j) for all i, j >= 1, where f(n) = [A336158(n),
 *          A364255(n), A365425(n)].
 * https://oeis.org/A365392
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of [A336158(n),
 *            A364255(n), A365425(n)]; computed by assigning ranks to triples
 *            in order of first appearance
 * Range:     u8 n <= 320, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A336158_a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    while ((m & 1) == 0) m >>= 1;
    if (m == 1) return (seq_t)1;
    uint64_t ex[64];
    int cnt = 0;
    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        ex[cnt++] = e;
    }
    if (m > 1) ex[cnt++] = 1;
    for (int i = 0; i < cnt; i++)
        for (int j = i + 1; j < cnt; j++)
            if (ex[i] < ex[j]) { uint64_t t = ex[i]; ex[i] = ex[j]; ex[j] = t; }
    uint32_t pr[70];
    int np = 0;
    for (uint32_t c = 2; np < cnt; c++) {
        bool ok = true;
        for (int j = 0; j < np && pr[j] * pr[j] <= c; j++)
            if (c % pr[j] == 0) { ok = false; break; }
        if (ok) pr[np++] = c;
    }
    seq_t res = 1;
    for (int i = 0; i < cnt; i++)
        for (uint64_t k = 0; k < ex[i]; k++) res *= (seq_t)pr[i];
    return res;
}

static seq_t A364255_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    uint32_t pr[70];
    int np = 0;
    for (uint32_t c = 2; np < 66; c++) {
        int ok = 1;
        for (int j = 0; j < np && pr[j] * pr[j] <= c; j++) {
            if (c % pr[j] == 0) { ok = 0; break; }
        }
        if (ok) pr[np++] = c;
    }
    int r = 0;
    for (idx_t t = n; t; t >>= 1) if (t & 1) r++;
    seq_t result = (seq_t)1;
    idx_t prev = 0, bitpos = 1, t = n;
    int i = 0;
    while (t) {
        if (t & 1) {
            idx_t e = bitpos - prev - 1;
            if (i + 1 == r) e += 1;
            prev = bitpos;
            uint64_t p = pr[i];
            idx_t v = 0;
            idx_t m = n;
            while (v < e && m % p == 0) { m /= p; v++; }
            for (idx_t k = 0; k < v; k++) result *= (seq_t)p;
            i++;
        }
        bitpos++;
        t >>= 1;
    }
    return result;
}

static seq_t A365425_pow(uint64_t base, uint64_t e)
{
    seq_t r = 1;
    seq_t b = (seq_t)base;
    while (e) {
        if (e & 1) r *= b;
        e >>= 1;
        if (e) b *= b;
    }
    return r;
}

static seq_t A365425_a(idx_t n)
{
    uint64_t ex[70];
    int r = 0;
    uint64_t prev = 0, cur = 0;
    idx_t t = n;
    while (t) {
        cur++;
        if (t & 1) {
            r++;
            if (r >= 2) ex[r] = cur - prev - 1;
            prev = cur;
        }
        t >>= 1;
    }
    if (r < 2) return (seq_t)1;
    ex[r] += 1;

    uint64_t v[70];
    int cnt = 0;
    for (int i = 2; i <= r; i++)
        if (ex[i] > 0) v[cnt++] = ex[i];

    for (int i = 0; i < cnt; i++)
        for (int j = i + 1; j < cnt; j++)
            if (v[i] < v[j]) { uint64_t x = v[i]; v[i] = v[j]; v[j] = x; }

    uint64_t pr[70];
    int pc = 0;
    for (uint64_t c = 2; pc < cnt; c++) {
        bool ok = true;
        for (int k = 0; k < pc; k++) {
            if (pr[k] * pr[k] > c) break;
            if (c % pr[k] == 0) { ok = false; break; }
        }
        if (ok) pr[pc++] = c;
    }

    seq_t res = 1;
    for (int i = 0; i < cnt; i++)
        res *= A365425_pow(pr[i], v[i]);
    return res;
}

static unsigned int *rank_cache = NULL;
static idx_t cache_max = 0;
static seq_t *t1 = NULL, *t2 = NULL, *t3 = NULL;
static size_t t_cnt = 0, t_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > cache_max) {
        rank_cache = (unsigned int *)realloc(rank_cache, (size_t)(n + 1) * sizeof(unsigned int));
        for (idx_t i = cache_max + 1; i <= n; i++) {
            seq_t x = A336158_a(i), y = A364255_a(i), z = A365425_a(i);
            size_t found = 0;
            for (size_t k = 0; k < t_cnt; k++) {
                if (t1[k] == x && t2[k] == y && t3[k] == z) { found = k + 1; break; }
            }
            if (!found) {
                if (t_cnt == t_cap) {
                    t_cap = t_cap ? t_cap * 2 : 256;
                    t1 = mem_resize(seq_t, t1, t_cap);
                    t2 = mem_resize(seq_t, t2, t_cap);
                    t3 = mem_resize(seq_t, t3, t_cap);
                }
                t1[t_cnt] = x; t2[t_cnt] = y; t3[t_cnt] = z;
                t_cnt++;
                found = t_cnt;
            }
            rank_cache[i] = (unsigned int)found;
        }
        cache_max = n;
    }
    return (seq_t)rank_cache[n];
}
