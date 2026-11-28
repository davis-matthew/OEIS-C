/*
 * A163273  Fixed points of A036742.
 * https://oeis.org/A163273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn, base
 * Formula:   a(n) = n-th k with A036742(k) = k, found by sorting 1..3999 in
 *            Roman-numeral lexicographic order and scanning
 * Range:     u8 none, u16 n <= 14, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static void A163273_int_to_roman(unsigned n, char *dest)
{
    static const struct {int val; const char *sym;} table[] = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100,  "C"}, {90,  "XC"}, {50,  "L"}, {40,  "XL"},
        {10,   "X"}, {9,   "IX"}, {5,   "V"}, {4,   "IV"},
        {1,    "I"}
    };
    const int NT = sizeof(table)/sizeof(table[0]);
    char *p = dest;
    for (int i = 0; i < NT; ++i) {
        while (n >= (unsigned)table[i].val) {
            const char *s = table[i].sym;
            while (*s) *p++ = *s++;
            n -= (unsigned)table[i].val;
        }
    }
    *p = '\0';
}

struct A163273_Entry {
    int     val;
    char    s[16];
};

static int A163273_cmp_entry(const void *a, const void *b)
{
    const struct A163273_Entry *ea = (const struct A163273_Entry *)a;
    const struct A163273_Entry *eb = (const struct A163273_Entry *)b;
    return strcmp(ea->s, eb->s);
}

seq_t a(idx_t n)
{
    enum { N = 3999 };
    static bool initialized = false;
    static int fixed[N];
    static int nfixed = 0;

    if (!initialized) {
        static struct A163273_Entry entries[N];
        for (unsigned i = 1; i <= (unsigned)N; ++i) {
            entries[i-1].val = (int)i;
            A163273_int_to_roman(i, entries[i-1].s);
        }
        qsort(entries, N, sizeof(entries[0]), A163273_cmp_entry);
        for (unsigned i = 0; i < (unsigned)N; ++i) {
            if (entries[i].val == (int)(i + 1))
                fixed[nfixed++] = entries[i].val;
        }
        initialized = true;
    }

    if (n >= 1 && n <= (idx_t)nfixed)
        return (seq_t)fixed[(unsigned)(n - 1)];
    return (seq_t)0;
}
