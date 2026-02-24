#ifndef TUILE_HPP
#define TUILE_HPP

#include <vector>

// -----------------------------
// Représente une tuile (matrice 0/1)
// -----------------------------
struct Tuile {
    std::vector<std::vector<int>> forme; // 1 = case occupée, 0 = vide
    char symbole;                         // pas indispensable ici, on garde
};

// -----------------------------
// Transformations de tuiles
// -----------------------------

// Tourne une matrice de 90° vers la droite
std::vector<std::vector<int>> rotationDroite(const std::vector<std::vector<int>>& m);

// Miroir horizontal (on inverse les colonnes)
std::vector<std::vector<int>> miroirHorizontal(const std::vector<std::vector<int>>& m);

// -----------------------------
// Générateurs de jeux de tuiles
// -----------------------------

// Ton ancien petit set de tuiles (pour tests rapides)
std::vector<Tuile> creerTuiles();

// Nouveau : catalogue plus large (tu peux l’étendre jusqu’à 96)
std::vector<Tuile> creerCatalogueTuiles();

#endif
