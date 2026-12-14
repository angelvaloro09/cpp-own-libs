#include "cppownlibs/util.hpp"

namespace util
{

void append_int(std::string &s, int n)
{
    char buf[12]; // "-2147483648" = 11 caracteres
    int pos = 12;
    unsigned u = abs_unsigned(n);
    do
    {
        buf[--pos] = static_cast<char>('0' + (u % 10u));
        u /= 10u;
    } while (u);
    if (n < 0)
        buf[--pos] = '-';
    s.append(buf + pos, static_cast<std::size_t>(12 - pos));
}

void copy_range(const int *source, int n, int *dest)
{
    for (int i = 0; i < n; ++i)
        dest[i] = source[i];
}

void merge(const int *a, int size_a, const int *b, int size_b, int *dest)
{
    if (a == nullptr || size_a < 0)
        size_a = 0;
    if (b == nullptr || size_b < 0)
        size_b = 0;

    int i = 0;
    int j = 0;
    int k = 0;

    while (i < size_a && j < size_b)
    {
        if (a[i] <= b[j])
        {
            dest[k++] = a[i++];
        }
        else
        {
            dest[k++] = b[j++];
        }
    }

    if (i < size_a)
    {
        copy_range(a + i, size_a - i, dest + k);
    }
    else if (j < size_b)
    {
        copy_range(b + j, size_b - j, dest + k);
    }
}

} // namespace util
