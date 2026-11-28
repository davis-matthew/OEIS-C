/*
 * A379962  Numbers k such that A276086(k)+1 is a perfect power (A001597),
 *          where A276086 is the primorial base exp-function.
 * https://oeis.org/A379962
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. a(n) lists the k >= 1 for which A276086(k)+1 is a
 *            perfect power, in increasing order. The k in the block
 *            [A002110(t), A002110(t+1)) are the numbers x = A276086(k) whose
 *            largest prime factor is prime(t+1). For each block, the code
 *            runs a depth-first search over the primorial-base digit vec...
 * Range:     u8 n <= 8, u16 n <= 22, u32 n <= 66, u64 n <= 93, u128 n <= 93,
 *            big any n
 * Validated: full, pass, 93 terms through n = 93 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned __int128 a379962_u128;

#define A379962_NP 26
#define A379962_XMAX ((uint64_t)0xFFFFFFFFFFFFFFFEULL)
#define A379962_HBITS 15
#define A379962_HSIZE ((size_t)1 << A379962_HBITS)

static uint32_t a379962_pr[A379962_NP];
static a379962_u128 a379962_P[A379962_NP + 1];
static uint8_t a379962_t64[64], a379962_t63[63], a379962_t65[65];
static uint8_t a379962_t11[11], a379962_t19[19], a379962_t37[37];
static uint64_t a379962_hash[A379962_HSIZE];
static bool a379962_inited = false;

static a379962_u128 *a379962_res = NULL;
static size_t a379962_cnt = 0, a379962_cap = 0;
static int a379962_next_t = 0;

static a379962_u128 *a379962_blk = NULL;
static size_t a379962_bcnt = 0, a379962_bcap = 0;

static size_t a379962_hidx(uint64_t v) {
    return (size_t)((v * 0x9E3779B97F4A7C15ULL) >> (64 - A379962_HBITS));
}

static void a379962_hins(uint64_t v) {
    size_t h = a379962_hidx(v);
    while (a379962_hash[h] != 0 && a379962_hash[h] != v)
        h = (h + 1) & (A379962_HSIZE - 1);
    a379962_hash[h] = v;
}

static bool a379962_hhas(uint64_t v) {
    size_t h = a379962_hidx(v);
    while (a379962_hash[h] != 0) {
        if (a379962_hash[h] == v) return true;
        h = (h + 1) & (A379962_HSIZE - 1);
    }
    return false;
}

static void a379962_mktab(uint8_t *t, uint32_t m) {
    for (uint32_t i = 0; i < m; i++) t[i] = 0;
    for (uint32_t i = 0; i < m; i++) {
        uint64_t s = (uint64_t)i * i % m;
        uint64_t c = s * i % m;
        t[s] |= 1;
        t[c] |= 2;
    }
}

static void a379962_init(void) {
    if (a379962_inited) return;
    int cnt = 0;
    for (uint32_t c = 2; cnt < A379962_NP; c++) {
        bool ok = true;
        for (uint32_t d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = false; break; }
        if (ok) a379962_pr[cnt++] = c;
    }
    a379962_P[0] = 1;
    for (int i = 0; i < A379962_NP; i++)
        a379962_P[i + 1] = a379962_P[i] * a379962_pr[i];
    a379962_mktab(a379962_t64, 64);
    a379962_mktab(a379962_t63, 63);
    a379962_mktab(a379962_t65, 65);
    a379962_mktab(a379962_t11, 11);
    a379962_mktab(a379962_t19, 19);
    a379962_mktab(a379962_t37, 37);
    /* all b^e with b >= 2, e >= 5, value <= 2^64-1 */
    for (int e = 5; e < 64; e++) {
        for (uint64_t b = 2;; b++) {
            a379962_u128 v = 1;
            bool over = false;
            for (int i = 0; i < e; i++) {
                v *= b;
                if (v > (a379962_u128)UINT64_MAX) { over = true; break; }
            }
            if (over) break;
            a379962_hins((uint64_t)v);
        }
    }
    a379962_inited = true;
}

static uint64_t a379962_isqrt(uint64_t y) {
    if (y < 2) return y;
    int bl = 0;
    { uint64_t t = y; while (t) { bl++; t >>= 1; } }
    uint64_t x0 = (uint64_t)1 << ((bl + 1) / 2);
    for (;;) {
        uint64_t x1 = (x0 + y / x0) / 2;
        if (x1 >= x0) break;
        x0 = x1;
    }
    return x0;
}

static bool a379962_is_cube(uint64_t y) {
    uint64_t lo = 1, hi = 2642245;
    while (lo <= hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        a379962_u128 c = (a379962_u128)mid * mid * mid;
        if (c == (a379962_u128)y) return true;
        if (c < (a379962_u128)y) lo = mid + 1;
        else hi = mid - 1;
    }
    return false;
}

static bool a379962_is_pp(uint64_t y) {
    unsigned f = a379962_t64[y & 63];
    if (f) f &= a379962_t63[y % 63];
    if (f) f &= a379962_t65[y % 65];
    if (f) f &= a379962_t11[y % 11];
    if (f) f &= a379962_t19[y % 19];
    if (f) f &= a379962_t37[y % 37];
    if (f & 1) {
        uint64_t r = a379962_isqrt(y);
        if (r * r == y) return true;
    }
    if (f & 2) {
        if (a379962_is_cube(y)) return true;
    }
    return a379962_hhas(y);
}

static void a379962_push(a379962_u128 k) {
    if (a379962_bcnt == a379962_bcap) {
        a379962_bcap = a379962_bcap ? 2 * a379962_bcap : 64;
        a379962_blk = (a379962_u128 *)realloc(a379962_blk,
                                              a379962_bcap * sizeof(a379962_u128));
        if (!a379962_blk) abort();
    }
    a379962_blk[a379962_bcnt++] = k;
}

static void a379962_dfs(int pos, uint64_t x, a379962_u128 k) {
    if (pos < 0) {
        if (a379962_is_pp(x + 1)) a379962_push(k);
        return;
    }
    if (pos == 0) {
        if (a379962_is_pp(x + 1)) a379962_push(k);
        if (x <= A379962_XMAX / 2 && a379962_is_pp(2 * x + 1)) a379962_push(k + 1);
        return;
    }
    uint32_t p = a379962_pr[pos];
    for (uint32_t d = 0;; d++) {
        a379962_dfs(pos - 1, x, k);
        if (d + 1 >= p) break;
        if (x > A379962_XMAX / p) break;
        x *= p;
        k += a379962_P[pos];
    }
}

static void a379962_block(int t) {
    a379962_bcnt = 0;
    uint32_t p = a379962_pr[t];
    uint64_t x = 1;
    a379962_u128 k = 0;
    for (uint32_t d = 1; d < p; d++) {
        if (x > A379962_XMAX / p) break;
        x *= p;
        k += a379962_P[t];
        a379962_dfs(t - 1, x, k);
    }
    /* insertion sort (few entries) */
    for (size_t i = 1; i < a379962_bcnt; i++) {
        a379962_u128 v = a379962_blk[i];
        size_t j = i;
        while (j > 0 && a379962_blk[j - 1] > v) {
            a379962_blk[j] = a379962_blk[j - 1];
            j--;
        }
        a379962_blk[j] = v;
    }
    for (size_t i = 0; i < a379962_bcnt; i++) {
        if (a379962_cnt == a379962_cap) {
            a379962_cap = a379962_cap ? 2 * a379962_cap : 128;
            a379962_res = (a379962_u128 *)realloc(a379962_res,
                                                  a379962_cap * sizeof(a379962_u128));
            if (!a379962_res) abort();
        }
        a379962_res[a379962_cnt++] = a379962_blk[i];
    }
}

static seq_t a379962_to_seq(a379962_u128 k) {
    uint64_t hi = (uint64_t)(k >> 64);
    uint64_t lo = (uint64_t)k;
    if (hi == 0) return (seq_t)lo;
    seq_t r = (seq_t)hi;
    r <<= 32;
    r <<= 32;
    r += (seq_t)lo;
    return r;
}

seq_t a(idx_t n) {
    a379962_init();
    if (n == 0) return (seq_t)0;
    while (a379962_cnt < (size_t)n && a379962_next_t < A379962_NP - 1) {
        a379962_block(a379962_next_t);
        a379962_next_t++;
    }
    if ((size_t)n > a379962_cnt) return (seq_t)0;
    return a379962_to_seq(a379962_res[(size_t)n - 1]);
}
