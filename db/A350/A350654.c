/*
 * A350654  Smallest k such that A349949(k) = n, or -1 if no such k exists.
 * https://oeis.org/A350654
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = min{k : A349949(k) = n}, found by a segmented sieve over
 *            k. For k >= 4, a divisor d of k (d < k, m = k/d) can only be
 *            "good" when d <= m+2, i.e. d*(d-2) <= k, so A349949(k) = 1 +
 *            #{good d | d*(d-2) <= k}. Good d <=> m == +-1 (mod d-1) or m ==
 *            +-1 (mod d+1). Divisors d <= 15 are handled by...
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 23, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define A350654_PAT   720720ULL
#define A350654_SEG   (2ULL * A350654_PAT)
#define A350654_MAXC  256
#define A350654_SMALL 1024ULL

/* ---- A349949, copied ---- */
static bool A349949_good_divisor(idx_t d, idx_t n) {
    if (d > 1) {
        idx_t dm1 = d - 1;
        if ((n + 1) % dm1 == 0 || (n - 1) % dm1 == 0) return true;
    }
    idx_t dp1 = d + 1;
    if (dp1 <= n + 1) {
        if ((n + 1) % dp1 == 0 || (n - 1) % dp1 == 0) return true;
    }
    return false;
}

static seq_t A349949_a(idx_t n) {
    if (n < 2) return 0;
    seq_t count = 0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            if (A349949_good_divisor(d, n)) ++count;
            idx_t d2 = n / d;
            if (d2 != d) {
                if (A349949_good_divisor(d2, n)) ++count;
            }
        }
    }
    return count;
}

/* ---- sieve state ---- */
static unsigned char *A350654_pat = NULL;
static unsigned char *A350654_seg = NULL;
static uint64_t *A350654_nxt = NULL;   /* 8 next-k values per d >= 16 */
static size_t A350654_dcap = 0;        /* number of d slots allocated */
static uint64_t A350654_dnext = 16;    /* first not-yet-activated d */
static uint64_t A350654_lo = 0;        /* start of next segment */
static uint64_t A350654_ans[A350654_MAXC];
static bool A350654_inited = false;

static int A350654_goodk(uint64_t d, uint64_t k) {
    if (d > 1 && ((k - 1) % (d - 1) == 0 || (k + 1) % (d - 1) == 0)) return 1;
    if ((k - 1) % (d + 1) == 0 || (k + 1) % (d + 1) == 0) return 1;
    return 0;
}

static void A350654_init(void) {
    uint64_t r, d;
    A350654_pat = (unsigned char *)malloc((size_t)A350654_PAT);
    A350654_seg = (unsigned char *)malloc((size_t)A350654_SEG);
    for (r = 0; r < A350654_PAT; r++) {
        int c = 1; /* d = k itself */
        uint64_t k = r + A350654_PAT;
        for (d = 1; d <= 15; d++)
            if (r % d == 0 && A350654_goodk(d, k)) c++;
        A350654_pat[r] = (unsigned char)c;
    }
    memset(A350654_ans, 0, sizeof(A350654_ans));
    A350654_inited = true;
}

static uint64_t A350654_L(uint64_t d) {
    return (d & 1) ? (d * d - 1) / 2 : d * d - 1;
}

static void A350654_activate(uint64_t d) {
    size_t idx = (size_t)(d - 16);
    if (idx >= A350654_dcap) {
        size_t nc = A350654_dcap ? A350654_dcap * 2 : 1024;
        while (nc <= idx) nc *= 2;
        A350654_nxt = (uint64_t *)realloc(A350654_nxt, nc * 8 * sizeof(uint64_t));
        A350654_dcap = nc;
    }
    uint64_t L = A350654_L(d);
    uint64_t mods[8], res[8];
    mods[0] = d - 1; res[0] = 1;
    mods[1] = d - 1; res[1] = d - 2;
    mods[2] = d + 1; res[2] = 1;
    mods[3] = d + 1; res[3] = d;
    mods[4] = L;     res[4] = 1;
    mods[5] = L;     res[5] = L - 1;
    mods[6] = L;     res[6] = d;
    mods[7] = L;     res[7] = L - d;
    uint64_t base = d - 2;
    int j;
    for (j = 0; j < 8; j++) {
        uint64_t M = mods[j];
        uint64_t m0 = base + ((res[j] % M) + M - (base % M)) % M;
        A350654_nxt[idx * 8 + j] = d * m0;
    }
}

static int A350654_min_unfound(void) {
    int c;
    for (c = 1; c < A350654_MAXC; c++)
        if (!A350654_ans[c]) return c;
    return A350654_MAXC;
}

static void A350654_process_segment(void) {
    uint64_t lo = A350654_lo, hi = lo + A350654_SEG;
    unsigned char *seg = A350654_seg;
    uint64_t d;

    memcpy(seg, A350654_pat, (size_t)A350654_PAT);
    memcpy(seg + A350654_PAT, A350654_pat, (size_t)A350654_PAT);

    while (A350654_dnext * (A350654_dnext - 2) < hi) {
        A350654_activate(A350654_dnext);
        A350654_dnext++;
    }

    for (d = 16; d < A350654_dnext; d++) {
        uint64_t *s = A350654_nxt + (size_t)(d - 16) * 8;
        uint64_t L = A350654_L(d);
        uint64_t st[8];
        uint64_t k;
        int j;
        st[0] = st[1] = d * (d - 1);
        st[2] = st[3] = d * (d + 1);
        st[4] = st[5] = st[6] = st[7] = d * L;
        for (j = 0; j < 4; j++) {
            uint64_t step = st[j];
            for (k = s[j]; k < hi; k += step) seg[k - lo]++;
            s[j] = k;
        }
        for (j = 4; j < 8; j++) {
            uint64_t step = st[j];
            for (k = s[j]; k < hi; k += step) seg[k - lo]--;
            s[j] = k;
        }
    }

    uint64_t i = 0;
    if (lo < A350654_SMALL) {
        for (; i < A350654_SMALL; i++) {
            uint64_t k = lo + i;
            if (k < 2) continue;
            int c = (int)A349949_a((idx_t)k);
            if (c > 0 && c < A350654_MAXC && !A350654_ans[c]) A350654_ans[c] = k;
        }
    }
    int thr = A350654_min_unfound();
    for (; i < A350654_SEG; i += 32) {
        unsigned char mx = 0;
        int j;
        for (j = 0; j < 32; j++) {
            unsigned char v = seg[i + j];
            mx = v > mx ? v : mx;
        }
        if ((int)mx >= thr) {
            for (j = 0; j < 32; j++) {
                int c = seg[i + j];
                if (c > 0 && !A350654_ans[c]) {
                    A350654_ans[c] = lo + i + j;
                    thr = A350654_min_unfound();
                }
            }
        }
    }
    A350654_lo = hi;
}

seq_t a(idx_t n) {
    if (!A350654_inited) A350654_init();
    if (n < 1 || n >= A350654_MAXC) return 0;
    while (!A350654_ans[n]) A350654_process_segment();
    return (seq_t)A350654_ans[n];
}
