#include "cppownlibs/ord.hpp"

#include "cppownlibs/util.hpp"

namespace ord
{

void bubble_sort(int arr[], int tam)
{
    int fin = tam;
    while (fin > 1)
    {
        int ultimo = 0;
        for (int j = 1; j < fin; j++)
        {
            if (arr[j - 1] > arr[j])
            {
                util::swap(arr[j - 1], arr[j]);
                ultimo = j;
            }
        }
        fin = ultimo;
    }
}

void bubble_sort(std::vector<int> &v)
{
    bubble_sort(v.data(), static_cast<int>(v.size()));
}

namespace
{

const int UMBRAL = 16; // tramos de hasta UMBRAL + 1 elementos se ordenan por inserción

void insertion_sort(int arr[], int izq, int der)
{
    for (int i = izq + 1; i <= der; i++)
    {
        int x = arr[i];
        int j = i - 1;
        while (j >= izq && arr[j] > x)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = x;
    }
}

// Ordena arr[izq..der] (ambos incluidos).
void quick_sort_range(int arr[], int izq, int der)
{
    while (der - izq >= UMBRAL)
    {
        int piv = util::median_of_three(arr[izq], arr[izq + (der - izq) / 2], arr[der]);

        // Partición en 3 vías: [izq, lt) < piv, [lt, gt] == piv, (gt, der] > piv
        int lt = izq, i = izq, gt = der;
        while (i <= gt)
        {
            if (arr[i] < piv)
            {
                util::swap(arr[lt], arr[i]);
                lt++;
                i++;
            }
            else if (arr[i] > piv)
            {
                util::swap(arr[i], arr[gt]);
                gt--;
            }
            else
            {
                i++;
            }
        }

        // Recursión sobre el lado menor; el mayor sigue en el bucle (pila O(log n)).
        if (lt - izq < der - gt)
        {
            quick_sort_range(arr, izq, lt - 1);
            izq = gt + 1;
        }
        else
        {
            quick_sort_range(arr, gt + 1, der);
            der = lt - 1;
        }
    }
    insertion_sort(arr, izq, der);
}

} // namespace

void quick_sort(int arr[], int tam)
{
    quick_sort_range(arr, 0, tam - 1);
}

void quick_sort(std::vector<int> &v)
{
    quick_sort(v.data(), static_cast<int>(v.size()));
}

std::vector<int> merge(const int a[], int size_a, const int b[], int size_b)
{
    int na = (a != nullptr && size_a > 0) ? size_a : 0;
    int nb = (b != nullptr && size_b > 0) ? size_b : 0;
    std::vector<int> res(static_cast<std::size_t>(na) + static_cast<std::size_t>(nb));
    if (!res.empty())
    {
        util::merge(a, na, b, nb, res.data());
    }
    return res;
}

std::vector<int> merge(const std::vector<int> &a, const std::vector<int> &b)
{
    return merge(a.data(), static_cast<int>(a.size()), b.data(), static_cast<int>(b.size()));
}

std::vector<int> blended_sort(int a[], int size_a, int b[], int size_b)
{
    if (a != nullptr && size_a > 1)
    {
        quick_sort(a, size_a);
    }
    if (b != nullptr && size_b > 1)
    {
        quick_sort(b, size_b);
    }
    return merge(a, size_a, b, size_b);
}

std::vector<int> blended_sort(std::vector<int> &a, std::vector<int> &b)
{
    return blended_sort(a.data(), static_cast<int>(a.size()), b.data(), static_cast<int>(b.size()));
}

} // namespace ord
