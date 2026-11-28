/*
 * A089585  Records in A005589.
 * https://oeis.org/A089585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, word
 * Formula:   a(n) = n-th distinct value of the running maximum (records) of
 *            A005589, where A005589(k) = letters in the US English name of k;
 *            computed by finding, for each target v, the least k with
 *            A005589(k) >= v via a greedy search over 3-digit groups
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A089585_grp(int x) {
    static const int ones[] = {0,3,3,5,4,4,3,5,5,4};
    static const int teens[] = {3,6,6,8,8,7,7,9,8,8};
    static const int tens[] = {0,0,6,6,5,5,5,7,6,6};
    int c = 0;
    if (x >= 100) { c += ones[x / 100] + 7; x %= 100; }
    if (x >= 20) { c += tens[x / 10] + ones[x % 10]; }
    else if (x >= 10) c += teens[x - 10];
    else c += ones[x];
    return c;
}

static const int A089585_sc[6] = {0, 8, 7, 7, 8, 11};

static int A089585_w(int s, int x) {
    return x ? A089585_grp(x) + A089585_sc[s] : 0;
}

static int A089585_letters(uint64_t n) {
    if (n == 0) return 4;
    int c = 0, s = 0;
    while (n > 0) {
        c += A089585_w(s, (int)(n % 1000));
        n /= 1000;
        s++;
    }
    return c;
}

/* returns least k with letters(k) >= v, or 0 with *ok=0 if impossible */
static uint64_t A089585_first(int v, int *ok) {
    int maxw[6], low[7], s, x, g;
    low[0] = 0;
    for (s = 0; s < 6; s++) {
        int m = 0;
        for (x = 1; x < 1000; x++) {
            int w = A089585_w(s, x);
            if (w > m) m = w;
        }
        maxw[s] = m;
        low[s + 1] = low[s] + m;
    }
    *ok = 1;
    for (g = 1; g <= 6; g++) {
        if (low[g] >= v) break;
    }
    if (g > 6) { *ok = 0; return 0; }
    uint64_t n = 0;
    int need = v;
    for (int i = g - 1; i >= 0; i--) {
        int pick = 0;
        for (x = (i == g - 1) ? 1 : 0; x < 1000; x++) {
            if (A089585_w(i, x) + low[i] >= need) { pick = x; break; }
        }
        need -= A089585_w(i, pick);
        n = n * 1000 + (uint64_t)pick;
    }
    return n;
}

seq_t a(idx_t n) {
    uint64_t count = 1;
    int last = 4;
    int v = 5;
    while (count < (uint64_t)n) {
        int ok;
        uint64_t k = A089585_first(v, &ok);
        if (!ok) break;
        int m = A089585_letters(k);
        if (m > last) { count++; last = m; }
        v++;
    }
    return (seq_t)last;
}
