#include "tridiagonal.h"

#include <cstddef> // Pour std::size_t : type des tailles et des indices
#include <stdexcept> // Pour std::invalid_argument : erreur si les tailles sont incompatibles

std::vector<double> resoudreTridiagonal(
    const std::vector<double>& sousDiag,
    const std::vector<double>& diag,
    const std::vector<double>& surDiag,
    const std::vector<double>& second
) {
    const std::size_t n = diag.size();

    if (n == 0 || sousDiag.size() != n || surDiag.size() != n || second.size() != n) {
        throw std::invalid_argument("resoudreTridiagonal : tailles incompatibles");
    }

    // Après la descente, la ligne i devient : x_i + c[i] * x_{i+1} = x[i]
    std::vector<double> c(n, 0.0);
    std::vector<double> x(n, 0.0);

    // Descente : on élimine x_{i-1} de la ligne i, puis on divise par le pivot
    // Le coefficient surDiag[0] n'est utile que s'il y a au moins deux inconnues, nous l'ignorons dans le cas contraire
    if (n > 1) {//condition qui est optionnelle puisqu'on teste déjà si n==0
        c[0] = surDiag[0] / diag[0];
    }

    x[0] = second[0] / diag[0];

    for (std::size_t i = 1; i < n; i++) {
        double pivot = diag[i] - sousDiag[i] * c[i - 1];
        // La dernière ligne n'a pas de coefficient supérieur utile.
        if (i < n - 1) {
            c[i] = surDiag[i] / pivot;
        }
        x[i] = (second[i] - sousDiag[i] * x[i - 1]) / pivot;
    }

    // Remontée : la dernière inconnue est connue (elle est déjà calculée car seule sur sa ligne après les transformations), on en déduit les précédentes
    for (std::size_t i = n - 1; i > 0; i--) {
        x[i - 1] -= c[i - 1] * x[i];
    }

    return x;
}
