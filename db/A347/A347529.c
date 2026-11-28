/*
 * A347529  Irregular triangle read by rows: T(n,k) is the sum of the subparts
 *          of the symmetric representation of sigma(n) that arise from the
 *          (2*k-1)-th double-staircase of the double-staircases diagram of n
 *          described in A335616, n >= 1, k >= 1, and the first element of
 *          column k is in row A000384(k).
 * https://oeis.org/A347529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = area of the subpart of the symmetric representation of
 *            sigma(n) that the odd index j = 2k-1 opens in row n of A237048
 *            (j | n). Method: build the Dyck paths for n and n-1 from A237591
 *            (segments of lengths ceil((n+1)/i-(i+1)/2) -
 *            ceil((n+1)/(i+1)-(i+2)/2), mirrored), and take the cells bet...
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A347529_cum(uint64_t n)
{
    uint64_t c = 0;
    for (uint64_t k = 1; ; ++k) {
        uint64_t h = k * (2 * k - 1);
        if (h > n) break;
        c += n - h + 1;
    }
    return c;
}

static uint64_t A347529_rowlen(uint64_t n)
{
    uint64_t L = 0;
    while ((L + 1) * (L + 2) / 2 <= n) L++;
    return L;
}

/* ceil((n+1)/k - (k+1)/2) for k with k(k+1)/2 <= n */
static uint64_t A347529_h(uint64_t n, uint64_t k)
{
    uint64_t num = 2 * n + 2 - k * (k + 1);
    return (num + 2 * k - 1) / (2 * k);
}

/* column heights under the Dyck path of n; H has room for indices 0..size-1, zeroed */
static void A347529_curve(uint64_t n, uint64_t *H)
{
    if (n == 0) return;
    uint64_t L = A347529_rowlen(n);
    uint64_t *len = (uint64_t *)malloc((L + 2) * sizeof(uint64_t));
    for (uint64_t k = 1; k <= L; ++k) {
        uint64_t hk = A347529_h(n, k);
        uint64_t hk1 = (k < L) ? A347529_h(n, k + 1) : 0;
        len[k] = hk - hk1;
    }
    uint64_t x = 0, y = n;
    for (uint64_t s = 0; s < 2 * L; ++s) {
        uint64_t v = (s < L) ? len[s + 1] : len[2 * L - s];
        if ((s & 1) == 0) {
            for (uint64_t c = 0; c < v; ++c) H[++x] = y;
        } else {
            y -= v;
        }
    }
    free(len);
}

static long long A347529_find(long long *par, long long i)
{
    while (par[i] != i) { par[i] = par[par[i]]; i = par[i]; }
    return i;
}

static uint64_t g_n;
static uint64_t *g_lo, *g_hi, *g_start;

static long long A347529_id(uint64_t x, uint64_t y)
{
    if (x > y) { uint64_t t = x; x = y; y = t; }
    if (x < 1 || x > g_n) return -1;
    if (g_lo[x] > g_hi[x]) return -1;
    if (y < g_lo[x] || y > g_hi[x]) return -1;
    return (long long)(g_start[x] + (y - g_lo[x]));
}

seq_t a(idx_t N)
{
    if (N < 1) return 0;
    uint64_t lo = 1, hi = (uint64_t)N;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A347529_cum(mid) >= (uint64_t)N) hi = mid;
        else lo = mid + 1;
    }
    uint64_t n = lo;
    uint64_t k = (uint64_t)N - A347529_cum(n - 1);
    uint64_t j = 2 * k - 1;
    if (n % j != 0) return 0;

    /* openings along A237048 row n */
    uint64_t L = A347529_rowlen(n);
    long long w = 0, level = -1, rank = 0;
    {
        /* first pass: find level of j */
        for (uint64_t i = 1; i <= L; ++i) {
            int bit;
            if (i & 1) bit = (n % i == 0);
            else bit = ((n - i / 2) % i == 0);
            if (bit) {
                if (i & 1) {
                    w++;
                    if (i == j) { level = w; break; }
                } else w--;
            }
        }
        if (level < 0) return 0;
        w = 0;
        for (uint64_t i = 1; i < j; ++i) {
            int bit;
            if (i & 1) bit = (n % i == 0);
            else bit = ((n - i / 2) % i == 0);
            if (bit) {
                if (i & 1) { w++; if (w == level) rank++; }
                else w--;
            }
        }
    }

    uint64_t *H = (uint64_t *)calloc(n + 3, sizeof(uint64_t));
    uint64_t *H0 = (uint64_t *)calloc(n + 3, sizeof(uint64_t));
    A347529_curve(n, H);
    A347529_curve(n - 1, H0);

    g_n = n;
    g_lo = (uint64_t *)calloc(n + 2, sizeof(uint64_t));
    g_hi = (uint64_t *)calloc(n + 2, sizeof(uint64_t));
    g_start = (uint64_t *)calloc(n + 2, sizeof(uint64_t));
    uint64_t cnt = 0;
    for (uint64_t x = 1; x <= n; ++x) {
        uint64_t l = H0[x] + 1;
        if (l < x) l = x;
        g_lo[x] = l;
        g_hi[x] = H[x];
        g_start[x] = cnt;
        if (l <= H[x]) cnt += H[x] - l + 1;
    }

    uint64_t *cx = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    uint64_t *cy = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    uint64_t *lay = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    long long *par = (long long *)malloc((cnt + 1) * sizeof(long long));
    uint64_t *area = (uint64_t *)calloc(cnt + 1, sizeof(uint64_t));
    uint64_t *bx = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));
    uint64_t *by = (uint64_t *)malloc((cnt + 1) * sizeof(uint64_t));

    for (uint64_t x = 1; x <= n; ++x) {
        if (g_lo[x] > g_hi[x]) continue;
        for (uint64_t y = g_lo[x]; y <= g_hi[x]; ++y) {
            uint64_t id = g_start[x] + (y - g_lo[x]);
            cx[id] = x; cy[id] = y; par[id] = (long long)id;
            uint64_t t = 1;
            while (x + t <= n && y + t <= H[x + t]) t++;
            lay[id] = t;
        }
    }
    for (uint64_t id = 0; id < cnt; ++id) {
        uint64_t x = cx[id], y = cy[id];
        long long nb[4];
        nb[0] = A347529_id(x + 1, y);
        nb[1] = A347529_id(x, y + 1);
        nb[2] = (x > 1) ? A347529_id(x - 1, y) : -1;
        nb[3] = (y > 1) ? A347529_id(x, y - 1) : -1;
        for (int q = 0; q < 4; ++q) {
            if (nb[q] < 0) continue;
            if (lay[nb[q]] != lay[id]) continue;
            long long ra = A347529_find(par, (long long)id);
            long long rb = A347529_find(par, nb[q]);
            if (ra != rb) par[ra] = rb;
        }
    }
    for (uint64_t id = 0; id < cnt; ++id) {
        long long r = A347529_find(par, (long long)id);
        if (area[r] == 0) { bx[r] = cx[id]; by[r] = cy[id]; }
        else if (cx[id] < bx[r] || (cx[id] == bx[r] && cy[id] > by[r])) {
            bx[r] = cx[id]; by[r] = cy[id];
        }
        area[r] += (cx[id] < cy[id]) ? 2 : 1;
    }

    uint64_t result = 0;
    for (uint64_t r = 0; r < cnt; ++r) {
        if (par[r] != (long long)r || lay[r] != (uint64_t)level) continue;
        long long smaller = 0;
        for (uint64_t s = 0; s < cnt; ++s) {
            if (s == r || par[s] != (long long)s || lay[s] != (uint64_t)level) continue;
            if (bx[s] < bx[r] || (bx[s] == bx[r] && by[s] > by[r])) smaller++;
        }
        if (smaller == rank) { result = area[r]; break; }
    }

    free(H); free(H0); free(g_lo); free(g_hi); free(g_start);
    free(cx); free(cy); free(lay); free(par); free(area); free(bx); free(by);
    return (seq_t)result;
}
