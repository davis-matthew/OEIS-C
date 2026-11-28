/*
 * A093789  Hook products of all partitions of 10.
 * https://oeis.org/A093789
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   a(n) = 10!/A003874(43-n), where A003874 lists the degrees of the
 *            irreducible representations of S_10 in increasing order; each
 *            degree is 10! divided by the hook product, found by enumerating
 *            all partitions of 10
 * Range:     u8 none, u16 n <= 32, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 42 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static unsigned long long A003874_degs[64];
static int A003874_ndegs = 0;

static unsigned long long A003874_hook_degree(const int *p, int len) {
    unsigned long long hp = 1;
    int i, j, k;
    for (i = 0; i < len; i++) {
        for (j = 0; j < p[i]; j++) {
            int leg = 0;
            for (k = i + 1; k < len; k++)
                if (p[k] > j) leg++;
            hp *= (unsigned long long)(p[i] - j + leg);
        }
    }
    return 3628800ULL / hp;
}

static void A003874_gen_parts(int *p, int len, int remaining, int maxpart) {
    int x;
    if (remaining == 0) {
        A003874_degs[A003874_ndegs++] = A003874_hook_degree(p, len);
        return;
    }
    for (x = (remaining < maxpart ? remaining : maxpart); x >= 1; x--) {
        p[len] = x;
        A003874_gen_parts(p, len + 1, remaining - x, x);
    }
}

seq_t a(idx_t n) {
    static bool computed = false;
    if (!computed) {
        int p[10];
        int i, j;
        A003874_ndegs = 0;
        A003874_gen_parts(p, 0, 10, 10);
        for (i = 1; i < A003874_ndegs; i++) {
            unsigned long long v = A003874_degs[i];
            j = i - 1;
            while (j >= 0 && A003874_degs[j] > v) {
                A003874_degs[j + 1] = A003874_degs[j];
                j--;
            }
            A003874_degs[j + 1] = v;
        }
        computed = true;
    }
    if (n < 1 || n > (idx_t)A003874_ndegs) return 0;
    {
        int idx = A003874_ndegs - (int)n; /* index of A003874(43-n), 0-based */
        return (seq_t)(3628800ULL / A003874_degs[idx]);
    }
}
