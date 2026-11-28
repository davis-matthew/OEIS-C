/*
 * A138138  A modular table of partitions. Triangle read by rows: row n lists
 *          the parts of the last section of the set of partitions of n.
 * https://oeis.org/A138138
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, less
 * Formula:   row n of the triangle is p(n-1) ones (p = A000041), followed by
 *            the partitions of n with all parts >= 2. The partitions are
 *            taken in increasing lexicographic order of their nonincreasing
 *            form, and each one is written in ascending order. Row n has
 *            A138137(n) = A006128(n) - A006128(n-1) terms. Foun...
 * Range:     u8 n <= 4630, u16 n <= 4630, u32 n <= 4630, u64 n <= 4630,
 *            u128 n <= 4630, big any n
 * Validated: full, pass, 4630 terms through n = 4630 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define MAXR 400

static uint64_t P_tab[MAXR + 2];
static uint64_t T_tab[MAXR + 2]; /* A006128 */
static int ready = 0;

static uint64_t ndiv(int m) {
    uint64_t c = 0;
    for (int i = 1; i * i <= m; i++)
        if (m % i == 0) c += (i * i == m) ? 1 : 2;
    return c;
}

static void init_tabs(void) {
    if (ready) return;
    P_tab[0] = 1;
    for (int i = 1; i <= MAXR; i++) {
        uint64_t pos = 0, neg = 0;
        for (int k = 1;; k++) {
            int g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            int g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += P_tab[i - g1];
                if (g2 <= i) pos += P_tab[i - g2];
            } else {
                neg += P_tab[i - g1];
                if (g2 <= i) neg += P_tab[i - g2];
            }
        }
        P_tab[i] = pos - neg;
    }
    T_tab[0] = 0;
    for (int n = 1; n <= MAXR; n++) {
        uint64_t s = 0;
        for (int m = 1; m <= n; m++) s += ndiv(m) * P_tab[n - m];
        T_tab[n] = s;
    }
    ready = 1;
}

static int buf[MAXR + 2];
static uint64_t g_pos;
static int g_found;
static int g_val;

static void gen(int rem, int maxp, int len) {
    if (g_found) return;
    if (rem == 0) {
        uint64_t L = (uint64_t)len;
        if (g_pos <= L) {
            g_val = buf[len - (int)g_pos]; /* ascending order = reversed buffer */
            g_found = 1;
        } else {
            g_pos -= L;
        }
        return;
    }
    int hi = maxp < rem ? maxp : rem;
    for (int k = 2; k <= hi && !g_found; k++) {
        if (rem - k == 1) continue;
        buf[len] = k;
        gen(rem - k, k, len + 1);
    }
}

seq_t a(idx_t N) {
    if (N == 0) return 0;
    init_tabs();
    uint64_t pos = (uint64_t)N;
    int r = 1;
    while (r < MAXR && T_tab[r] < pos) r++;
    pos -= T_tab[r - 1];
    if (pos <= P_tab[r - 1]) return (seq_t)1;
    pos -= P_tab[r - 1];
    g_pos = pos;
    g_found = 0;
    g_val = 0;
    gen(r, r, 0);
    return (seq_t)g_val;
}
