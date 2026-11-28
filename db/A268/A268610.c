/*
 * A268610  Indices of records in A004290.
 * https://oeis.org/A268610
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = n-th index m at which A004290(m) sets a new record.
 *            Search over m: a candidate m is ruled out when some positive 0/1
 *            multiple of m is shorter than the current record. That is
 *            checked by reduction m = 2^a*5^b*c, by meet-in-the-middle subset
 *            sums of 10^i mod m, or by a bitset of subset sums....
 * Range:     u8 n <= 10, u16 n <= 22, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

static idx_t *R_idx = 0;
static size_t R_n = 0, R_icap = 0;
static uint64_t R_m = 0;
static uint8_t *R_rec = 0;
static size_t R_len = 0, R_rcap = 0;
static uint16_t *R_ub = 0;
static size_t R_ubcap = 0;

static size_t W_cap = 0;
static uint32_t *W_stamp = 0, *W_par = 0, *W_q = 0;
static uint8_t *W_dig = 0, *W_buf = 0;
static uint64_t *W_bits = 0, *W_T = 0, *W_D = 0;
static uint32_t W_sv = 0;

static uint32_t L_res[1 << 16];
static uint32_t H_res[1 << 16];

static void A268610_ensure(uint64_t m) {
    if (m + 2 <= W_cap) return;
    size_t nc = W_cap * 2;
    if (nc < (size_t)m + 2) nc = (size_t)m + 2;
    if (nc < 1024) nc = 1024;
    free(W_stamp); free(W_par); free(W_q); free(W_dig); free(W_buf);
    free(W_bits); free(W_T); free(W_D);
    W_stamp = (uint32_t *)calloc(nc, sizeof(uint32_t));
    W_par = (uint32_t *)malloc(nc * sizeof(uint32_t));
    W_q = (uint32_t *)malloc(nc * sizeof(uint32_t));
    W_dig = (uint8_t *)malloc(nc);
    W_buf = (uint8_t *)malloc(nc + 2);
    size_t nw = nc / 64 + 2;
    W_bits = (uint64_t *)calloc(nw, sizeof(uint64_t));
    W_T = (uint64_t *)calloc(nw, sizeof(uint64_t));
    W_D = (uint64_t *)calloc(2 * nw + 4, sizeof(uint64_t));
    W_sv = 0;
    W_cap = nc;
}

/* exact A004290(m) as digit string (most significant first) in W_buf; returns length */
static size_t A268610_bfs(uint32_t m) {
    uint32_t s = 1 % m;
    if (s == 0) { W_buf[0] = 1; return 1; }
    if (++W_sv == 0) { memset(W_stamp, 0, W_cap * sizeof(uint32_t)); W_sv = 1; }
    size_t f = 0, r = 0;
    W_q[r++] = s; W_stamp[s] = W_sv; W_par[s] = s; W_dig[s] = 1;
    bool found = false;
    while (f < r && !found) {
        uint32_t x = W_q[f++];
        for (int d = 0; d < 2; d++) {
            uint32_t y = (uint32_t)(((uint64_t)x * 10 + (uint64_t)d) % m);
            if (W_stamp[y] != W_sv) {
                W_stamp[y] = W_sv; W_par[y] = x; W_dig[y] = (uint8_t)d; W_q[r++] = y;
                if (y == 0) { found = true; break; }
            }
        }
    }
    size_t len = 0;
    uint32_t y = 0;
    while (y != s) { W_buf[len++] = W_dig[y]; y = W_par[y]; }
    W_buf[len++] = 1;
    for (size_t i = 0, j = len - 1; i < j; i++, j--) {
        uint8_t t = W_buf[i]; W_buf[i] = W_buf[j]; W_buf[j] = t;
    }
    return len;
}

/* length bound of some positive 0/1 multiple of m with <= k+h digits, or 0 if none */
static unsigned A268610_mitm(uint32_t m, int k, int h) {
    uint64_t p = 1 % m;
    L_res[0] = 0;
    for (int t = 0; t < k; t++) {
        uint32_t base = (uint32_t)1 << t;
        for (uint32_t j = 0; j < base; j++) {
            uint64_t v = (uint64_t)L_res[j] + p;
            if (v >= m) v -= m;
            L_res[base + j] = (uint32_t)v;
            if (v == 0) return (unsigned)(t + 1);
        }
        p = p * 10 % m;
    }
    uint32_t lsz = (uint32_t)1 << k;
    for (uint32_t i = 0; i < lsz; i++) {
        uint32_t v = L_res[i];
        W_bits[v >> 6] |= (uint64_t)1 << (v & 63);
    }
    unsigned res = 0;
    H_res[0] = 0;
    for (int t = 0; t < h && !res; t++) {
        uint32_t base = (uint32_t)1 << t;
        for (uint32_t j = 0; j < base; j++) {
            uint64_t v = (uint64_t)H_res[j] + p;
            if (v >= m) v -= m;
            H_res[base + j] = (uint32_t)v;
            uint32_t tg = v ? (uint32_t)(m - v) : 0;
            if (W_bits[tg >> 6] & ((uint64_t)1 << (tg & 63))) { res = (unsigned)(k + t + 1); break; }
        }
        p = p * 10 % m;
    }
    for (uint32_t i = 0; i < lsz; i++) {
        uint32_t v = L_res[i];
        W_bits[v >> 6] &= ~((uint64_t)1 << (v & 63));
    }
    return res;
}

/* exact minimal length of a positive 0/1 multiple of m if it is <= L1, else 0 */
static unsigned A268610_bitset(uint32_t m, unsigned L1) {
    size_t W = ((size_t)m + 63) / 64;
    uint64_t *T = W_T, *D = W_D;
    memset(T, 0, (W + 2) * sizeof(uint64_t));
    unsigned j0 = L1 < 16 ? L1 : 16;
    uint64_t p = 1 % m;
    L_res[0] = 0;
    for (unsigned t = 0; t < j0; t++) {
        uint32_t base = (uint32_t)1 << t;
        for (uint32_t j = 0; j < base; j++) {
            uint64_t v = (uint64_t)L_res[j] + p;
            if (v >= m) v -= m;
            L_res[base + j] = (uint32_t)v;
            if (v == 0) return t + 1;
            T[v >> 6] |= (uint64_t)1 << (v & 63);
        }
        p = p * 10 % m;
    }
    unsigned msh = m & 63;
    for (unsigned j = j0; j < L1; j++) {
        memset(D, 0, (2 * W + 4) * sizeof(uint64_t));
        memcpy(D, T, W * sizeof(uint64_t));
        for (size_t i = 0; i < W; i++) {
            uint64_t pos = (uint64_t)m + 64 * (uint64_t)i;
            size_t wi = (size_t)(pos >> 6);
            unsigned s = (unsigned)(pos & 63);
            D[wi] |= T[i] << s;
            if (s) D[wi + 1] |= T[i] >> (64 - s);
        }
        for (size_t w = 0; w < W; w++) {
            uint64_t pos = 64 * (uint64_t)w + m - p;
            size_t wi = (size_t)(pos >> 6);
            unsigned s = (unsigned)(pos & 63);
            uint64_t v = D[wi] >> s;
            if (s) v |= D[wi + 1] << (64 - s);
            T[w] |= v;
        }
        if (msh) T[W - 1] &= ((uint64_t)1 << msh) - 1;
        T[p >> 6] |= (uint64_t)1 << (p & 63);
        if (T[0] & 1) return j + 1;
        p = p * 10 % m;
    }
    return 0;
}

static void A268610_step(void) {
    uint64_t m = ++R_m;
    A268610_ensure(m);
    if (m + 1 > R_ubcap) {
        size_t nc = R_ubcap ? R_ubcap * 2 : 1024;
        while (nc < (size_t)m + 1) nc *= 2;
        R_ub = (uint16_t *)realloc(R_ub, nc * sizeof(uint16_t));
        R_ubcap = nc;
    }
    uint32_t mm = (uint32_t)m;
    if (R_len > 0) {
        unsigned L1 = (unsigned)(R_len - 1);
        uint64_t c = m;
        unsigned a2 = 0, b5 = 0;
        while (c % 2 == 0) { c /= 2; a2++; }
        while (c % 5 == 0) { c /= 5; b5++; }
        unsigned e = a2 > b5 ? a2 : b5;
        if (c < m && (unsigned)R_ub[c] + e <= L1) {
            R_ub[m] = (uint16_t)(R_ub[c] + e);
            return;
        }
        if (L1 >= 1) {
            int bl = 0;
            while (bl < 64 && ((uint64_t)1 << bl) <= m) bl++;
            int k1 = (bl + 1) / 2;
            if (k1 > 16) k1 = 16;
            if (k1 > (int)L1) k1 = (int)L1;
            if (k1 < 1) k1 = 1;
            int h1 = (int)L1 - k1;
            if (h1 > 12) h1 = 12;
            if (h1 < 0) h1 = 0;
            unsigned r = A268610_mitm(mm, k1, h1);
            if (r && r <= L1) { R_ub[m] = (uint16_t)r; return; }
            if ((int)L1 > k1 + h1) {
                int k2 = L1 < 16 ? (int)L1 : 16;
                int h2 = (int)L1 - k2;
                if (h2 > 16) h2 = 16;
                r = A268610_mitm(mm, k2, h2);
                if (r && r <= L1) { R_ub[m] = (uint16_t)r; return; }
                if ((int)L1 > k2 + h2) {
                    r = A268610_bitset(mm, L1);
                    if (r && r <= L1) { R_ub[m] = (uint16_t)r; return; }
                }
            }
        }
    }
    size_t len = A268610_bfs(mm);
    R_ub[m] = (uint16_t)(len > 65535 ? 65535 : len);
    bool rec = false;
    if (len > R_len) rec = true;
    else if (len == R_len && memcmp(W_buf, R_rec, len) > 0) rec = true;
    if (!rec) return;
    if (len > R_rcap) {
        R_rcap = len * 2;
        R_rec = (uint8_t *)realloc(R_rec, R_rcap);
    }
    memcpy(R_rec, W_buf, len);
    R_len = len;
    if (R_n == R_icap) {
        R_icap = R_icap ? R_icap * 2 : 64;
        R_idx = (idx_t *)realloc(R_idx, R_icap * sizeof(idx_t));
    }
    R_idx[R_n++] = (idx_t)m;
}

seq_t a(idx_t n) {
    while (R_n < (size_t)n) A268610_step();
    return (seq_t)R_idx[n - 1];
}
