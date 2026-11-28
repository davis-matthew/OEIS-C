/*
 * A372575  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A276085(i) = A276085(j), for all i, j >= 1, where A276085 is
 *          the primorial base log-function.
 * https://oeis.org/A372575
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A276085, where
 *            A276085 is fully additive with A276085(p) =
 *            A002110(A000720(p)-1). Labels are assigned in order of first
 *            appearance. Equality of A276085 values is tested exactly through
 *            the primorial-base digit vector (with carries), which avoids
 *            over...
 * Range:     u8 n <= 353, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   build_primes_upto, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/build_primes_upto.h"
#include "../utils/mem.h"

static uint64_t *rg_pr = NULL;
static size_t rg_pc = 0;
static uint64_t rg_lim = 0;

static uint32_t *rg_lab = NULL;
static size_t rg_done = 0, rg_cap = 0;

static uint32_t *rg_pool = NULL;
static size_t rg_poolLen = 0, rg_poolCap = 0;
static size_t *rg_off = NULL;
static uint32_t *rg_len = NULL;
static uint64_t *rg_hash = NULL;
static size_t rg_nd = 0, rg_dcap = 0;
static int64_t *rg_tab = NULL;
static size_t rg_tabSize = 0;

static void rg_ensure_primes(uint64_t m) {
    if (rg_pr && rg_lim >= 2 * m + 100) return;
    uint64_t lim = 2 * m + 100;
    if (lim < 2000) lim = 2000;
    uint64_t *nl = NULL;
    size_t nc = 0;
    build_primes_upto((idx_t)lim, &nl, &nc);
    free(rg_pr);
    rg_pr = nl;
    rg_pc = nc;
    rg_lim = lim;
}

static void rg_rehash(size_t ns) {
    free(rg_tab);
    rg_tab = (int64_t *)malloc(ns * sizeof(int64_t));
    rg_tabSize = ns;
    for (size_t i = 0; i < ns; i++) rg_tab[i] = -1;
    for (size_t d = 0; d < rg_nd; d++) {
        size_t s = (size_t)(rg_hash[d] & (ns - 1));
        while (rg_tab[s] >= 0) s = (s + 1) & (ns - 1);
        rg_tab[s] = (int64_t)d;
    }
}

static uint32_t rg_label_of(uint64_t m) {
    uint32_t vec[128];
    size_t vl = 0;
    if (m > 1) {
        rg_ensure_primes(m);
        size_t ep[40];
        uint32_t ec[40];
        size_t k = 0;
        uint64_t r = m;
        for (size_t i = 0; i < rg_pc; i++) {
            uint64_t p = rg_pr[i];
            if (p * p > r) break;
            if (r % p == 0) {
                uint32_t e = 0;
                while (r % p == 0) { r /= p; e++; }
                ep[k] = i; ec[k] = e; k++;
            }
        }
        if (r > 1) {
            size_t lo = 0, hi = rg_pc;
            while (lo < hi) {
                size_t mid = (lo + hi) >> 1;
                if (rg_pr[mid] < r) lo = mid + 1; else hi = mid;
            }
            ep[k] = lo; ec[k] = 1; k++;
        }
        size_t i = 0, pos = 0;
        uint64_t carry = 0;
        while (i < k || carry > 0) {
            if (carry == 0) pos = ep[i];
            uint64_t c = carry;
            if (i < k && ep[i] == pos) { c += ec[i]; i++; }
            uint64_t base = rg_pr[pos];
            uint64_t digit = c % base;
            carry = c / base;
            if (digit) {
                vec[vl++] = (uint32_t)pos;
                vec[vl++] = (uint32_t)digit;
            }
            pos++;
        }
    }
    uint64_t h = 1469598103934665603ULL;
    for (size_t i = 0; i < vl; i++) {
        h ^= vec[i];
        h *= 1099511628211ULL;
    }
    h ^= (uint64_t)vl;
    h *= 1099511628211ULL;
    h ^= h >> 29;

    if (rg_tabSize == 0) rg_rehash(1024);
    size_t s = (size_t)(h & (rg_tabSize - 1));
    while (rg_tab[s] >= 0) {
        size_t d = (size_t)rg_tab[s];
        if (rg_hash[d] == h && rg_len[d] == vl &&
            (vl == 0 || memcmp(rg_pool + rg_off[d], vec, vl * sizeof(uint32_t)) == 0))
            return (uint32_t)(d + 1);
        s = (s + 1) & (rg_tabSize - 1);
    }
    if (rg_nd == rg_dcap) {
        rg_dcap = rg_dcap ? rg_dcap * 2 : 1024;
        rg_off = (size_t *)realloc(rg_off, rg_dcap * sizeof(size_t));
        rg_len = (uint32_t *)realloc(rg_len, rg_dcap * sizeof(uint32_t));
        rg_hash = (uint64_t *)realloc(rg_hash, rg_dcap * sizeof(uint64_t));
    }
    if (rg_poolLen + vl > rg_poolCap) {
        rg_poolCap = (rg_poolCap + vl) * 2 + 1024;
        rg_pool = (uint32_t *)realloc(rg_pool, rg_poolCap * sizeof(uint32_t));
    }
    rg_off[rg_nd] = rg_poolLen;
    rg_len[rg_nd] = (uint32_t)vl;
    rg_hash[rg_nd] = h;
    if (vl) memcpy(rg_pool + rg_poolLen, vec, vl * sizeof(uint32_t));
    rg_poolLen += vl;
    rg_tab[s] = (int64_t)rg_nd;
    rg_nd++;
    if (rg_nd * 2 > rg_tabSize) rg_rehash(rg_tabSize * 2);
    return (uint32_t)rg_nd;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if ((size_t)n > rg_done) {
        if ((size_t)n > rg_cap) {
            size_t nc = rg_cap ? rg_cap : 1024;
            while (nc < (size_t)n) nc *= 2;
            rg_lab = (uint32_t *)realloc(rg_lab, nc * sizeof(uint32_t));
            rg_cap = nc;
        }
        for (size_t m = rg_done + 1; m <= (size_t)n; m++)
            rg_lab[m - 1] = rg_label_of((uint64_t)m);
        rg_done = (size_t)n;
    }
    return (seq_t)rg_lab[n - 1];
}
