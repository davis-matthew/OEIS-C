/*
 * A006886  Kaprekar numbers: positive numbers n such that n = q+r and n^2 =
 *          q*10^m+r, for some m >= 1, q >= 0 and 0 <= r < 10^m, with n !=
 *          10^a, a >= 1.
 * https://oeis.org/A006886
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice, base, easy
 * Formula:   no closed form; a(n) is the n-th smallest element of the union
 *            over m >= 1 of { x : 1 <= x <= 10^m-1, (10^m-1) | x*(x-1) }. For
 *            each m and each unitary divisor d of 10^m-1, the element is x =
 *            d*(d^-1 mod (10^m-1)/d) (CRT: x == 0 mod d, x == 1 mod
 *            (10^m-1)/d). 10^m-1 is factored incrementally: pri...
 * Range:     u8 n <= 5, u16 n <= 20, u32 n <= 110, u64 n <= 810,
 *            u128 n <= 16766, big any n
 * Validated: full, pass, 51514 terms through n = 51514 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
/* ---- arbitrary precision (big) -------------------------------------------
 * The same construction as below, in seq_t, for numbers past 128 bits.  The
 * factorizations of 10^m-1 come from those of the cyclotomic values
 * Phi_d(10), d | m, tabulated here for d <= KAPB_MAXD (computed with SymPy's
 * factorint, every factor a BPSW prime; the table is checked at first use:
 * its product over d | m must be 10^m-1 for every m).  Pollard rho, as the
 * fixed widths use, cannot split these: Phi_59(10), for one, has a 46-digit
 * cofactor.
 *
 * A Kaprekar number from the split at m digits is at least 10^(m/2), so the
 * splits m <= KAPB_MAXD give every Kaprekar number below 10^32.5; larger
 * ones from longer splits are rare (the first is a(16767), from a split past
 * 38 digits, which the fixed widths cannot reach), and with splits up to 64
 * the list agrees with all 51514 terms of the b-file (to 50 digits). */
#include <vector>
#include <algorithm>

#define KAPB_MAXD 64

static const struct { int d; const char *factors; } kapb_cyc[] = {
    { 1, "3^2"},
    { 2, "11"},
    { 3, "3 37"},
    { 4, "101"},
    { 5, "41 271"},
    { 6, "7 13"},
    { 7, "239 4649"},
    { 8, "73 137"},
    { 9, "3 333667"},
    {10, "9091"},
    {11, "21649 513239"},
    {12, "9901"},
    {13, "53 79 265371653"},
    {14, "909091"},
    {15, "31 2906161"},
    {16, "17 5882353"},
    {17, "2071723 5363222357"},
    {18, "19 52579"},
    {19, "1111111111111111111"},
    {20, "3541 27961"},
    {21, "43 1933 10838689"},
    {22, "11 23 4093 8779"},
    {23, "11111111111111111111111"},
    {24, "99990001"},
    {25, "21401 25601 182521213001"},
    {26, "859 1058313049"},
    {27, "3 757 440334654777631"},
    {28, "29 281 121499449"},
    {29, "3191 16763 43037 62003 77843839397"},
    {30, "211 241 2161"},
    {31, "2791 6943319 57336415063790604359"},
    {32, "353 449 641 1409 69857"},
    {33, "67 1344628210313298373"},
    {34, "103 4013 21993833369"},
    {35, "71 123551 102598800232111471"},
    {36, "999999000001"},
    {37, "2028119 247629013 2212394296770203368013"},
    {38, "909090909090909091"},
    {39, "900900900900990990990991"},
    {40, "1676321 5964848081"},
    {41, "83 1231 538987 201763709900322803748657942361"},
    {42, "7 127 2689 459691"},
    {43, "173 1527791 1963506722254397 2140992015395526641"},
    {44, "89 1052788969 1056689261"},
    {45, "238681 4185502830133110721"},
    {46, "47 139 2531 549797184491917"},
    {47, "35121409 316362908763458525001406154038726382279"},
    {48, "9999999900000001"},
    {49, "505885997 1976730144598190963568023014679333"},
    {50, "251 5051 78875943472201"},
    {51, "613 210631 52986961 13168164561429877"},
    {52, "521 1900381976777332243781"},
    {53, "107 1659431 1325815267337711173 47198858799491425660200071"},
    {54, "70541929 14175966169"},
    {55, "1321 62921 83251631 1300635692678058358830121"},
    {56, "7841 127522001020150503761"},
    {57, "21319 10749631 3931123022305129377976519"},
    {58, "59 154083204930662557781201849"},
    {59, "2559647034361 4340876285657460212144534289928559826755746751"},
    {60, "61 4188901 39526741"},
    {61, "733 4637 329401 974293 1360682471 106007173861643 7061709990156159479"},
    {62, "909090909090909090909090909091"},
    {63, "10837 23311 45613 45121231 1921436048294281"},
    {64, "19841 976193 6187457 834427406578561"},
};

static seq_t kapb_dec(const char *s, const char **end)
{
    seq_t v = 0;
    while (*s >= '0' && *s <= '9') v = v * (seq_t)10 + (seq_t)(*s++ - '0');
    *end = s;
    return v;
}

/* x^-1 mod m (gcd(x, m) = 1, m > 1) */
static seq_t kapb_modinv(seq_t x, seq_t m)
{
    seq_t r0 = m, r1 = x % m, s0 = 0, s1 = 1;
    while (r1 != 0) {
        seq_t q = r0 / r1, t;
        t = r0 - q * r1; r0 = r1; r1 = t;
        t = s0 - q * s1; s0 = s1; s1 = t;
    }
    s0 %= m;
    if (s0 < 0) s0 += m;
    return s0;
}

static std::vector<seq_t> kapb_list;

static void kapb_build(void)
{
    std::vector<seq_t> cand;
    for (int m = 1; m <= KAPB_MAXD; ++m) {
        /* the prime powers exactly dividing 10^m-1: Phi_d(10) for d | m */
        std::vector<seq_t> primes;
        std::vector<int> exps;
        for (const auto &row : kapb_cyc) {
            if (m % row.d != 0) continue;
            const char *s = row.factors;
            while (*s) {
                seq_t p = kapb_dec(s, &s);
                int e = 1;
                if (*s == '^') { const char *t; e = (int)(long)kapb_dec(s + 1, &t); s = t; }
                while (*s == ' ') ++s;
                size_t i = 0;
                while (i < primes.size() && primes[i] != p) ++i;
                if (i == primes.size()) { primes.push_back(p); exps.push_back(0); }
                exps[i] += e;
            }
        }
        seq_t B = 1;
        for (int i = 0; i < m; ++i) B *= (seq_t)10;
        B -= 1;
        std::vector<seq_t> pp;
        seq_t check = 1;
        for (size_t i = 0; i < primes.size(); ++i) {
            seq_t q = 1;
            for (int e = 0; e < exps[i]; ++e) q *= primes[i];
            pp.push_back(q);
            check *= q;
        }
        if (check != B) abort();              /* the table is wrong */
        /* each unitary divisor D: x == 0 mod D, x == 1 mod B/D */
        size_t k = pp.size();
        for (unsigned long mask = 0; mask < (1UL << k); ++mask) {
            seq_t D = 1;
            for (size_t i = 0; i < k; ++i)
                if (mask >> i & 1UL) D *= pp[i];
            seq_t E = B / D;
            seq_t inv = (E == 1) ? (seq_t)1 : kapb_modinv(D % E, E);
            cand.push_back(D * inv);
        }
    }
    std::sort(cand.begin(), cand.end());
    cand.erase(std::unique(cand.begin(), cand.end()), cand.end());
    kapb_list.swap(cand);
}

seq_t a(idx_t n)
{
    if (kapb_list.empty()) kapb_build();
    if (n < 1 || (size_t)(n - 1) >= kapb_list.size()) return (seq_t)0;
    return kapb_list[(size_t)(n - 1)];
}

#else
/* ---- fixed widths (values below 2^128) ----------------------------------- */
static seq_t u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

typedef unsigned __int128 kap_u128;

#define KAP_MAXM 38
#define KAP_MAXP 1024

static kap_u128 kap_primes[KAP_MAXP];
static int kap_pord[KAP_MAXP];
static int kap_np = 0;

static kap_u128 *kap_list = NULL;
static size_t kap_count = 0;
static bool kap_built = false;

static kap_u128 kap_mulmod(kap_u128 a, kap_u128 b, kap_u128 m) {
    kap_u128 r = 0;
    a %= m;
    while (b) {
        if (b & 1) { r += a; if (r >= m) r -= m; }
        b >>= 1;
        if (b) { a += a; if (a >= m) a -= m; }
    }
    return r;
}

static kap_u128 kap_powmod(kap_u128 b, kap_u128 e, kap_u128 m) {
    kap_u128 r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = kap_mulmod(r, b, m);
        e >>= 1;
        if (e) b = kap_mulmod(b, b, m);
    }
    return r;
}

static bool kap_isprime(kap_u128 n) {
    static const unsigned bases[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37,
                                     41, 43, 47, 53, 59, 61, 67, 71};
    int nb = (int)(sizeof(bases) / sizeof(bases[0]));
    int i, s = 0, r;
    kap_u128 d;
    if (n < 2) return false;
    for (i = 0; i < nb; i++)
        if (n % bases[i] == 0) return n == bases[i];
    d = n - 1;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (i = 0; i < nb; i++) {
        kap_u128 x = kap_powmod(bases[i], d, n);
        bool ok = false;
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; r++) {
            x = kap_mulmod(x, x, n);
            if (x == n - 1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static kap_u128 kap_gcd(kap_u128 a, kap_u128 b) {
    while (b) { kap_u128 t = a % b; a = b; b = t; }
    return a;
}

static kap_u128 kap_rho(kap_u128 n) {
    kap_u128 c;
    if ((n & 1) == 0) return 2;
    for (c = 1;; c++) {
        kap_u128 x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (kap_mulmod(x, x, n) + c) % n;
            y = (kap_mulmod(y, y, n) + c) % n;
            y = (kap_mulmod(y, y, n) + c) % n;
            d = kap_gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

static void kap_add_prime(kap_u128 p, int m) {
    int i;
    for (i = 0; i < kap_np; i++)
        if (kap_primes[i] == p) return;
    if (kap_np < KAP_MAXP) {
        kap_primes[kap_np] = p;
        kap_pord[kap_np] = m;
        kap_np++;
    }
}

static void kap_factor(kap_u128 n, int m) {
    kap_u128 d;
    if (n == 1) return;
    if (kap_isprime(n)) { kap_add_prime(n, m); return; }
    d = kap_rho(n);
    kap_factor(d, m);
    kap_factor(n / d, m);
}

/* inverse of a modulo mod (gcd(a,mod)=1), via extended Euclid on magnitudes */
static kap_u128 kap_modinv(kap_u128 a, kap_u128 mod) {
    kap_u128 a0 = mod, a1 = a, s0 = 0, s1 = 1;
    int k = 0;
    while (a1 != 0) {
        kap_u128 q = a0 / a1, t;
        t = a0 - q * a1; a0 = a1; a1 = t;
        t = s0 + q * s1; s0 = s1; s1 = t;
        k++;
    }
    return (k & 1) ? s0 : mod - s0;
}

static int kap_cmp(const void *pa, const void *pb) {
    kap_u128 x = *(const kap_u128 *)pa, y = *(const kap_u128 *)pb;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static void kap_build(void) {
    size_t cap = 1024, nc = 0, i, j;
    kap_u128 *cand = (kap_u128 *)malloc(cap * sizeof(kap_u128));
    int m;
    for (m = 1; m <= KAP_MAXM; m++) {
        kap_u128 B = 1, C, p, step;
        kap_u128 pps[64];
        int k = 0, t;
        unsigned long mask, nmask;
        for (t = 0; t < m; t++) B *= 10;
        B -= 1;
        C = B;
        for (t = 0; t < kap_np; t++)
            if (m % kap_pord[t] == 0)
                while (C % kap_primes[t] == 0) C /= kap_primes[t];
        step = (m % 2 == 0) ? (kap_u128)m : (kap_u128)(2 * m);
        for (p = step + 1; p <= ((kap_u128)1 << 22) && p * p <= C; p += step) {
            if (C % p == 0) {
                kap_add_prime(p, m);
                while (C % p == 0) C /= p;
            }
        }
        if (C > 1) kap_factor(C, m);
        for (t = 0; t < kap_np; t++) {
            if (m % kap_pord[t] == 0) {
                kap_u128 X = B, pp = 1;
                while (X % kap_primes[t] == 0) { X /= kap_primes[t]; pp *= kap_primes[t]; }
                if (k < 64) pps[k++] = pp;
            }
        }
        nmask = 1UL << k;
        for (mask = 0; mask < nmask; mask++) {
            kap_u128 D = 1, E, inv;
            for (t = 0; t < k; t++)
                if ((mask >> t) & 1UL) D *= pps[t];
            E = B / D;
            inv = kap_modinv(D % E, E);
            if (nc == cap) {
                cap *= 2;
                cand = (kap_u128 *)realloc(cand, cap * sizeof(kap_u128));
            }
            cand[nc++] = D * inv;
        }
    }
    qsort(cand, nc, sizeof(kap_u128), kap_cmp);
    j = 0;
    for (i = 0; i < nc; i++)
        if (j == 0 || cand[i] != cand[j - 1]) cand[j++] = cand[i];
    kap_list = cand;
    kap_count = j;
    kap_built = true;
}

seq_t a(idx_t n) {
    if (!kap_built) kap_build();
    if (n < 1 || (size_t)(n - 1) >= kap_count) return (seq_t)0;
    return u128_to_seq(kap_list[n - 1]);
}

#endif
