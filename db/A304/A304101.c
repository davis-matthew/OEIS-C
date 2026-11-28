/*
 * A304101  Restricted growth sequence transform of A278222(A048679(n)).
 * https://oeis.org/A304101
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = RGS transform of b(n) = A278222(A048679(n)); b(n) is
 *            identified with the multiset of 1-run lengths in binary of
 *            A048679(n), and A048679(n) is the Zeckendorf word of n (A003714)
 *            rewritten 01->1, 0->0. Computed by scanning n = 0..N and
 *            numbering distinct multisets by first occurrence (1,2,3,...
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { unsigned char k[48]; } A304101_key;

static A304101_key *A304101_keys = NULL;
static size_t A304101_nkeys = 0, A304101_kcap = 0;
static unsigned *A304101_res = NULL;
static size_t A304101_nres = 0, A304101_rcap = 0;

static void A304101_key_of(uint64_t n, A304101_key *key)
{
    uint64_t fib[100];
    int f[100], len = 0, i, nf = 0;
    memset(key, 0, sizeof(*key));
    fib[0] = 1; fib[1] = 2;
    nf = 2;
    while (nf < 92 && fib[nf - 1] <= n - (n > 0 ? 0 : 0) && fib[nf - 1] + fib[nf - 2] > fib[nf - 1]) {
        if (fib[nf - 1] > n) break;
        fib[nf] = fib[nf - 1] + fib[nf - 2];
        nf++;
    }
    /* Zeckendorf word, msb first, from highest fib <= n */
    {
        int top = -1, j;
        uint64_t r = n;
        for (j = nf - 1; j >= 0; j--) if (fib[j] <= r && r > 0) { top = j; break; }
        if (top >= 0) {
            for (j = top; j >= 0; j--) {
                if (fib[j] <= r) { f[len++] = 1; r -= fib[j]; }
                else f[len++] = 0;
            }
        }
    }
    /* rewrite 01 -> 1, 0 -> 0 and collect run lengths of 1s */
    {
        int runs[64], nr = 0, cur = 0;
        i = 0;
        while (i < len) {
            int bit;
            if (f[i] == 0 && i + 1 < len && f[i + 1] == 1) { bit = 1; i += 2; }
            else { bit = f[i]; i++; }
            if (bit) cur++;
            else if (cur) { runs[nr++] = cur; cur = 0; }
        }
        if (cur) runs[nr++] = cur;
        {
            int x, y;
            for (x = 1; x < nr; x++) {
                int v = runs[x];
                y = x - 1;
                while (y >= 0 && runs[y] < v) { runs[y + 1] = runs[y]; y--; }
                runs[y + 1] = v;
            }
        }
        for (i = 0; i < nr && i < 48; i++) key->k[i] = (unsigned char)runs[i];
    }
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    while (A304101_nres <= target) {
        A304101_key key;
        size_t i, id = 0;
        A304101_key_of((uint64_t)A304101_nres, &key);
        for (i = 0; i < A304101_nkeys; i++)
            if (memcmp(A304101_keys[i].k, key.k, sizeof(key.k)) == 0) { id = i + 1; break; }
        if (!id) {
            if (A304101_nkeys == A304101_kcap) {
                A304101_kcap = A304101_kcap ? A304101_kcap * 2 : 64;
                A304101_keys = (A304101_key *)realloc(A304101_keys, A304101_kcap * sizeof(A304101_key));
                if (!A304101_keys) abort();
            }
            A304101_keys[A304101_nkeys++] = key;
            id = A304101_nkeys;
        }
        if (A304101_nres == A304101_rcap) {
            A304101_rcap = A304101_rcap ? A304101_rcap * 2 : 256;
            A304101_res = (unsigned *)realloc(A304101_res, A304101_rcap * sizeof(unsigned));
            if (!A304101_res) abort();
        }
        A304101_res[A304101_nres++] = (unsigned)id;
    }
    return (seq_t)A304101_res[target];
}
