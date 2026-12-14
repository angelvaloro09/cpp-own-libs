// ord: algoritmos de ordenamiento (in-place, de menor a mayor). Usa util::swap.
#ifndef CPPOWNLIBS_ORD_HPP
#define CPPOWNLIBS_ORD_HPP

#include <vector>

namespace ord
{

// Estable. O(n^2) peor caso, O(n) si ya está ordenado.
void bubble_sort(int arr[], int tam);
void bubble_sort(std::vector<int> &v);

// No estable. O(n log n) promedio. Eficiente con valores repetidos.
void quick_sort(int arr[], int tam);
void quick_sort(std::vector<int> &v);

// Mezcla dos secuencias previamente ordenadas en un nuevo vector.
std::vector<int> merge(const int a[], int size_a, const int b[], int size_b);
std::vector<int> merge(const std::vector<int> &a, const std::vector<int> &b);

// Ordena ambas secuencias in-place (usando quick_sort) y las mezcla en un nuevo vector.
std::vector<int> blended_sort(int a[], int size_a, int b[], int size_b);
std::vector<int> blended_sort(std::vector<int> &a, std::vector<int> &b);

} // namespace ord

#endif // CPPOWNLIBS_ORD_HPP
