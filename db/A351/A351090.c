/*
 * A351090  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A351091(i) = A351091(j) and A351092(i) = A351092(j), for all i,
 *          j >= 1.
 * https://oeis.org/A351090
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = restricted growth sequence transform of [A351091(n),
 *            A351092(n)]; both depend only on the odd part m of n, so keys
 *            are the exact exponent vectors of the primes in those two
 *            products (the 1-digit and 2-digit positions in the ternary
 *            expansions of the odd divisors of m), and ids are assigned...
 * Range:     u8 n <= 510, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A351090_P 41
#define A351090_L (2 * A351090_P)
#define A351090_TB (1u << 22)

static uint32_t *A351090_ids = 0;     /* id of odd k at index (k-1)/2 */
static size_t A351090_idcap = 0;
static uint32_t *A351090_keys = 0;    /* distinct keys, L counts each */
static size_t A351090_keycap = 0;
static uint32_t A351090_nkeys = 0;
static uint32_t *A351090_tab = 0;     /* stores key index + 1 */
static uint64_t A351090_done = 0;     /* largest odd k processed */

static void A351090_add(uint32_t *c, uint64_t d)
{
    int pos = 0;
    while (d > 0 && pos < A351090_P) {
        unsigned r = (unsigned)(d % 3);
        if (r == 1) c[pos]++;
        else if (r == 2) c[A351090_P + pos]++;
        d /= 3;
        pos++;
    }
}

static uint32_t A351090_id_of(uint64_t k)
{
    uint32_t c[A351090_L];
    memset(c, 0, sizeof(c));
    for (uint64_t i = 1; i <= k / i; i += 2) {
        if (k % i == 0) {
            A351090_add(c, i);
            uint64_t q = k / i;
            if (q != i) A351090_add(c, q);
        }
    }
    uint64_t h = 1469598103934665603ULL;
    for (int i = 0; i < A351090_L; i++) {
        h ^= c[i];
        h *= 1099511628211ULL;
        h ^= h >> 29;
    }
    uint32_t pos = (uint32_t)(h & (A351090_TB - 1));
    for (;;) {
        uint32_t e = A351090_tab[pos];
        if (e == 0) break;
        if (memcmp(A351090_keys + (size_t)(e - 1) * A351090_L, c, sizeof(c)) == 0)
            return e;
        pos = (pos + 1) & (A351090_TB - 1);
    }
    if ((size_t)A351090_nkeys + 1 > A351090_keycap) {
        size_t nc = A351090_keycap ? A351090_keycap * 2 : 1024;
        A351090_keys = (uint32_t *)realloc(A351090_keys, nc * A351090_L * sizeof(uint32_t));
        A351090_keycap = nc;
    }
    memcpy(A351090_keys + (size_t)A351090_nkeys * A351090_L, c, sizeof(c));
    A351090_nkeys++;
    A351090_tab[pos] = A351090_nkeys;
    return A351090_nkeys;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 0) return (seq_t)0;
    while ((m & 1) == 0) m >>= 1;
    if (!A351090_tab) {
        A351090_tab = (uint32_t *)calloc(A351090_TB, sizeof(uint32_t));
        A351090_done = 0;
    }
    if (m > A351090_done) {
        size_t need = (size_t)((m + 1) / 2);
        if (need > A351090_idcap) {
            size_t nc = A351090_idcap ? A351090_idcap : 1024;
            while (nc < need) nc *= 2;
            A351090_ids = (uint32_t *)realloc(A351090_ids, nc * sizeof(uint32_t));
            A351090_idcap = nc;
        }
        for (uint64_t k = A351090_done + 2 - (A351090_done == 0 ? 1 : 0); k <= m; k += 2)
            A351090_ids[(k - 1) / 2] = A351090_id_of(k);
        A351090_done = m;
    }
    return (seq_t)A351090_ids[(m - 1) / 2];
}
