/*
 * A005692  Shortest wins at Beanstalk.
 * https://oeis.org/A005692
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. Beanstalk game: from an even number
 *            the move is forced to n/2; from an odd n>1 the player picks 3n-1
 *            or 3n+1. The player who reaches 1 wins. a(n) is the length of
 *            the win from 2n+1 when the winner plays to win as fast as
 *            possible and the loser to lose as slowly as possi...
 * Range:     u8 n <= 372, u16 n <= 999, u32 n <= 999, u64 n <= 999,
 *            u128 n <= 999, big any n
 * Validated: full, pass, 1000 terms through n = 999 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

/* Positions x are odd and below 2^(D+1) (each halving move lowers the bit
   length by at most one), and D reaches 263, so x needs up to ~270 bits:
   kept in 5 limbs. (The old code used unsigned __int128; 3x+1 wrapped and a
   wrapped 0 collided with the empty hash key: SIGSEGV at n = 535.) */
#define BS_L 5
typedef struct { uint64_t w[BS_L]; } bs_u;

static int bs_is(const bs_u *x, uint64_t v)
{
    int i;
    if (x->w[0] != v) return 0;
    for (i = 1; i < BS_L; i++) if (x->w[i]) return 0;
    return 1;
}
static int bs_bitlen(const bs_u *x)
{
    int i;
    for (i = BS_L - 1; i >= 0; i--)
        if (x->w[i]) return 64 * i + 64 - __builtin_clzll(x->w[i]);
    return 0;
}
/* y = 3x + 1 (j = 1) or 3x - 1 (j = 0), x odd > 1; returns 0 on overflow */
static int bs_3x(const bs_u *x, int j, bs_u *y)
{
    unsigned __int128 c = j ? 1 : 0;
    int i;
    for (i = 0; i < BS_L; i++) {
        c += (unsigned __int128)x->w[i] * 3;
        y->w[i] = (uint64_t)c;
        c >>= 64;
    }
    if (c) return 0;
    if (!j) {                                  /* subtract 1 (3x >= 9) */
        for (i = 0; i < BS_L; i++) { if (y->w[i]--) break; }
    }
    return 1;
}
static int bs_ctz(const bs_u *y)
{
    int i;
    for (i = 0; i < BS_L; i++) if (y->w[i]) return 64 * i + __builtin_ctzll(y->w[i]);
    return 64 * BS_L;
}
static void bs_shr(bs_u *y, int v)
{
    int q = v / 64, r = v % 64, i;
    for (i = 0; i < BS_L; i++) {
        uint64_t lo = i + q < BS_L ? y->w[i + q] : 0;
        uint64_t hi = i + q + 1 < BS_L ? y->w[i + q + 1] : 0;
        y->w[i] = r ? (lo >> r) | (hi << (64 - r)) : lo;
    }
}

/* Memo of the bounds per position: keys live in a limb pool, each using as
   many limbs as it needs, and a table entry is 16 bytes (up to ~19 million
   positions for n <= 560). Bounds: wT = least D known winning, wF = largest
   D known not winning (lT, lF the same for losing). */
struct bs_ent { uint32_t off; uint16_t len; int16_t wT, wF, lT, lF; };
#define BS_NONE 30000
static struct bs_ent *bs_tab = NULL;
static size_t bs_cap = 0, bs_cnt = 0;
static uint64_t *bs_pool = NULL;
static size_t bs_plen = 0, bs_pcap = 0;

static int bs_len(const bs_u *x)
{
    int l = BS_L;
    while (l > 1 && x->w[l - 1] == 0) l--;
    return l;
}
static size_t bs_hash_l(const uint64_t *w, int l)
{
    uint64_t h = (uint64_t)l;
    int i;
    for (i = 0; i < l; i++) { h ^= w[i]; h *= 0x9E3779B97F4A7C15ULL; h ^= h >> 29; }
    return (size_t)h;
}
static void bs_grow(void)
{
    size_t ncap = bs_cap ? bs_cap * 2 : (size_t)1 << 16, i;
    struct bs_ent *nt = (struct bs_ent *)calloc(ncap, sizeof(struct bs_ent));
    if (!nt) exit(EXIT_FAILURE);
    for (i = 0; i < bs_cap; i++)
        if (bs_tab[i].len) {
            size_t h = bs_hash_l(bs_pool + bs_tab[i].off, bs_tab[i].len) & (ncap - 1);
            while (nt[h].len) h = (h + 1) & (ncap - 1);
            nt[h] = bs_tab[i];
        }
    free(bs_tab);
    bs_tab = nt;
    bs_cap = ncap;
}
static size_t bs_find(const bs_u *x)
{
    int l = bs_len(x), i;
    size_t h;
    if ((bs_cnt + 1) * 10 >= bs_cap * 7) bs_grow();
    h = bs_hash_l(x->w, l) & (bs_cap - 1);
    while (bs_tab[h].len) {
        if (bs_tab[h].len == l) {
            const uint64_t *k = bs_pool + bs_tab[h].off;
            for (i = 0; i < l && k[i] == x->w[i]; i++) ;
            if (i == l) return h;
        }
        h = (h + 1) & (bs_cap - 1);
    }
    if (bs_plen + (size_t)l > bs_pcap) {
        size_t nc = bs_pcap ? bs_pcap + bs_pcap / 2 : (size_t)1 << 20;
        uint64_t *np = (uint64_t *)realloc(bs_pool, nc * sizeof(uint64_t));
        if (!np) exit(EXIT_FAILURE);
        bs_pool = np;
        bs_pcap = nc;
    }
    for (i = 0; i < l; i++) bs_pool[bs_plen + i] = x->w[i];
    bs_tab[h].off = (uint32_t)bs_plen;
    bs_tab[h].len = (uint16_t)l;
    bs_plen += (size_t)l;
    bs_tab[h].wT = BS_NONE;
    bs_tab[h].wF = -1;
    bs_tab[h].lT = BS_NONE;
    bs_tab[h].lF = -1;
    bs_cnt++;
    return h;
}

static bool bs_win(const bs_u *x, int D);
static bool bs_lose(const bs_u *x, int D);

/* from odd x > 1, option j: number of forced moves k, and next odd value */
static void bs_option(const bs_u *x, int j, int *k, bs_u *xp)
{
    int v;
    if (!bs_3x(x, j, xp)) { *k = 1 << 30; return; }   /* far beyond any D */
    v = bs_ctz(xp);
    *k = 1 + v;
    bs_shr(xp, v);
}

static bool bs_win(const bs_u *x, int D)
{
    size_t i;
    int j, k;
    bs_u xp;
    bool res = false;
    if (bs_is(x, 1)) return false;
    if (D < bs_bitlen(x) - 1) return false;
    i = bs_find(x);
    if (D >= bs_tab[i].wT) return true;
    if (D <= bs_tab[i].wF) return false;
    for (j = 0; j < 2 && !res; j++) {
        bs_option(x, j, &k, &xp);
        if (k > D) continue;
        if (k & 1) res = bs_lose(&xp, D - k);
        else res = bs_win(&xp, D - k);
    }
    i = bs_find(x);
    if (res) { if (D < bs_tab[i].wT) bs_tab[i].wT = D; }
    else { if (D > bs_tab[i].wF) bs_tab[i].wF = D; }
    return res;
}

static bool bs_lose(const bs_u *x, int D)
{
    size_t i;
    int j, k;
    bs_u xp;
    bool res = true;
    if (bs_is(x, 1)) return true;
    if (D < bs_bitlen(x) - 1) return false;
    i = bs_find(x);
    if (D >= bs_tab[i].lT) return true;
    if (D <= bs_tab[i].lF) return false;
    for (j = 0; j < 2 && res; j++) {
        bs_option(x, j, &k, &xp);
        if (k > D) { res = false; break; }
        if (k & 1) res = bs_win(&xp, D - k);
        else res = bs_lose(&xp, D - k);
    }
    i = bs_find(x);
    if (res) { if (D < bs_tab[i].lT) bs_tab[i].lT = D; }
    else { if (D > bs_tab[i].lF) bs_tab[i].lF = D; }
    return res;
}

seq_t a(idx_t n)
{
    bs_u x = {{0}};
    int D;
    x.w[0] = 2 * (uint64_t)n + 1;
    if (bs_is(&x, 1)) return (seq_t)0;
    for (D = 1; ; D += 2)
        if (bs_win(&x, D)) return (seq_t)D;
}
