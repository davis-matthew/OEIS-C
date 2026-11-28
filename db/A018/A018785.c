/*
 * A018785  Terms of A001273 with trailing 9's stripped (at n=13 term becomes
 *          periodic with period 49).
 * https://oeis.org/A018785
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(0..7) by direct search (smallest number of height n under the
 *            sum-of-squares-of-digits map, trailing 9's stripped). For n >=
 *            8, a(n) = Q(n), where A001273(n) = (Q(n)+1)*10^e(n) - 1. Q(n) is
 *            the smallest digit block (digits 1..8) that, padded with 9's,
 *            has digit-square sum A001273(n-1). The stat...
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define A018785_MAXD 14
static int a018785_bcost[81];
static int a018785_blen[81];
static int a018785_bq[81];
static unsigned char a018785_bdig[81][A018785_MAXD];
static unsigned char a018785_cur[A018785_MAXD];

static int a018785_better(const unsigned char *x, int lx, const unsigned char *y, int ly) {
    int i, m = lx > ly ? lx : ly;
    for (i = 0; i < m; i++) {
        int dx = i < lx ? x[i] : 9;
        int dy = i < ly ? y[i] : 9;
        if (dx != dy) return dx < dy;
    }
    return 0;
}

static void a018785_enum(int len, int mind, int q) {
    int r = q % 81, cost = 81 * len - q, d;
    if (a018785_bcost[r] < 0 || cost < a018785_bcost[r] ||
        (cost == a018785_bcost[r] &&
         a018785_better(a018785_cur, len, a018785_bdig[r], a018785_blen[r]))) {
        a018785_bcost[r] = cost;
        a018785_blen[r] = len;
        a018785_bq[r] = q;
        memcpy(a018785_bdig[r], a018785_cur, (size_t)len);
    }
    if (len == A018785_MAXD) return;
    for (d = mind; d <= 8; d++) {
        a018785_cur[len] = (unsigned char)d;
        a018785_enum(len + 1, d, q + d * d);
    }
}

static uint64_t a018785_ssd(uint64_t x) {
    uint64_t s = 0;
    while (x) { uint64_t d = x % 10; s += d * d; x /= 10; }
    return s;
}

static int a018785_height(uint64_t x) {
    int c = 0;
    while (x != 1) { x = a018785_ssd(x); c++; if (c > 64) return -1; }
    return c;
}

static uint64_t a018785_small(int n) {
    uint64_t m;
    for (m = 1; m < 10000000ULL; m++)
        if (a018785_height(m) == n) return m;
    return 0;
}

static uint64_t a018785_init_tab[8];
static uint64_t a018785_s7;
static bool a018785_done = false;

static void a018785_init(void) {
    int i;
    for (i = 0; i < 81; i++) a018785_bcost[i] = -1;
    a018785_enum(0, 1, 0);
    for (i = 0; i <= 7; i++) {
        uint64_t x = a018785_small(i);
        if (i == 7) a018785_s7 = x;
        while (x > 0 && x % 10 == 9) x /= 10;
        a018785_init_tab[i] = x;
    }
    a018785_done = true;
}

seq_t a(idx_t n) {
    uint64_t S, Q = 0, steps, k;
    int i;
    if (!a018785_done) a018785_init();
    if (n <= 7) return (seq_t)a018785_init_tab[(int)n];
    if (n >= 13) n = 13 + (n - 13) % 49;
    S = a018785_s7 % 729;
    steps = (uint64_t)n - 7;
    for (k = 0; k < steps; k++) {
        int r = (int)(S % 81);
        uint64_t q = (uint64_t)a018785_bq[r] % 729;
        uint64_t e, p, j;
        Q = 0;
        for (i = 0; i < a018785_blen[r]; i++) Q = Q * 10 + a018785_bdig[r][i];
        e = (((S + 729 - q) % 729) / 81) % 9;
        p = 1;
        for (j = 0; j < e; j++) p = p * 10 % 729;
        S = (((Q + 1) % 729) * p + 728) % 729;
    }
    return (seq_t)Q;
}
