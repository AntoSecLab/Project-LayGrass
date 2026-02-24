#include "Tuile.hpp"

// ==============================
// rotation à droite (90°)
// ==============================
std::vector<std::vector<int>> rotationDroite(const std::vector<std::vector<int>>& m) {
    int h = (int)m.size();
    int w = (int)m[0].size();
    std::vector<std::vector<int>> res(w, std::vector<int>(h, 0));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            res[j][h - 1 - i] = m[i][j];
    return res;
}

// ==============================
// miroir horizontal (inversion des colonnes)
// ==============================
std::vector<std::vector<int>> miroirHorizontal(const std::vector<std::vector<int>>& m) {
    int h = (int)m.size();
    int w = (int)m[0].size();
    std::vector<std::vector<int>> res(h, std::vector<int>(w, 0));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            res[i][w - 1 - j] = m[i][j];
    return res;
}

// ==============================
// Catalogue complet (~96 tuiles)
// ==============================
std::vector<Tuile> creerCatalogueTuiles() {
    std::vector<Tuile> t;

    // --- FORMES DE BASE ---
    t.push_back({ {{1}}, '#' });                              // 1x1
    t.push_back({ {{1,1}}, '#' });                            // 2 horizontal
    t.push_back({ {{1},{1}}, '#' });                          // 2 vertical
    t.push_back({ {{1,1,1}}, '#' });                          // 3 horizontal
    t.push_back({ {{1},{1},{1}}, '#' });                      // 3 vertical
    t.push_back({ {{1,1},{1,1}}, '#' });                      // carré 2x2
    t.push_back({ {{1,1,1,1}}, '#' });                        // 4 horizontal
    t.push_back({ {{1,1,1,1,1}}, '#' });                      // 5 horizontal
    t.push_back({ {{1},{1},{1},{1}}, '#' });                  // 4 vertical
    t.push_back({ {{1},{1},{1},{1},{1}}, '#' });              // 5 vertical

    // --- FORMES L ---
    t.push_back({ {{1,0,0},{1,0,0},{1,1,1}}, '#' });          // L 4 haut-gauche
    t.push_back({ {{0,0,1},{0,0,1},{1,1,1}}, '#' });          // L 4 haut-droit
    t.push_back({ {{1,1,1},{1,0,0},{1,0,0}}, '#' });          // L 4 bas-gauche
    t.push_back({ {{1,1,1},{0,0,1},{0,0,1}}, '#' });          // L 4 bas-droit
    t.push_back({ {{1,0},{1,0},{1,1},{1,0}}, '#' });          // L longue
    t.push_back({ {{1,0},{1,1},{0,1},{0,1}}, '#' });          // L pliée
    t.push_back({ {{1,0},{1,0},{1,1}}, '#' });                // petit L 3
    t.push_back({ {{0,1},{0,1},{1,1}}, '#' });                // petit L miroir
    t.push_back({ {{1,0},{1,1},{1,0}}, '#' });                // L en pilier

    // --- FORMES T ---
    t.push_back({ {{1,1,1},{0,1,0}}, '#' });                  // T compact
    t.push_back({ {{0,1,0},{1,1,1},{0,1,0}}, '#' });          // T plein (3x3)
    t.push_back({ {{1,1,1},{0,1,0},{0,1,0}}, '#' });          // T long
    t.push_back({ {{1,1,1},{0,1,0},{1,1,1}}, '#' });          // double T
    t.push_back({ {{1,1,1,1,1},{0,0,1,0,0}}, '#' });          // T géant

    // --- FORMES U / C ---
    t.push_back({ {{1,1,1},{1,0,1}}, '#' });                  // U classique
    t.push_back({ {{1,1,1},{1,0,1},{1,1,1}}, '#' });          // U plein
    t.push_back({ {{1,1,0},{1,0,0},{1,1,1}}, '#' });          // C ouvert
    t.push_back({ {{0,1,1},{0,0,1},{1,1,1}}, '#' });          // C miroir
    t.push_back({ {{1,1,1,1},{1,0,0,1}}, '#' });              // U large

    // --- FORMES S / Z ---
    t.push_back({ {{0,1,1},{1,1,0}}, '#' });                  // S 3x2
    t.push_back({ {{1,1,0},{0,1,1}}, '#' });                  // Z 3x2
    t.push_back({ {{0,1,1,0},{1,1,0,0}}, '#' });              // S 4x2
    t.push_back({ {{1,1,0,0},{0,1,1,0}}, '#' });              // Z 4x2
    t.push_back({ {{0,1,1},{1,1,0},{0,1,0}}, '#' });          // S compact
    t.push_back({ {{1,0,0},{1,1,1},{0,0,1}}, '#' });          // Z large

    // --- FORMES CROIX ---
    t.push_back({ {{0,1,0},{1,1,1},{0,1,0}}, '#' });          // croix 3x3
    t.push_back({ {{1,0,1},{1,1,1},{0,1,0}}, '#' });          // croix miroir
    t.push_back({ {{1,1,1},{1,0,1},{1,1,1}}, '#' });          // carré troué
    t.push_back({ {{0,1,0},{1,1,1},{1,0,1}}, '#' });          // croix décalée
    t.push_back({ {{1,0,1},{1,1,1},{1,0,1}}, '#' });          // étoile 3x3

    // --- ESCALIERS / SERPENTS ---
    t.push_back({ {{1,0,0},{1,1,0},{0,1,1}}, '#' });          // escalier 3x3
    t.push_back({ {{0,0,1},{0,1,1},{1,1,0}}, '#' });          // escalier miroir
    t.push_back({ {{1,0,0,0},{1,1,0,0},{0,1,1,0},{0,0,1,1}}, '#' });  // escalier long
    t.push_back({ {{0,0,1,1},{0,1,1,0},{1,1,0,0},{1,0,0,0}}, '#' });  // escalier inverse
    t.push_back({ {{1,1,0,0},{0,1,1,0},{0,0,1,1}}, '#' });    // serpent 3x4

    // --- FORMES GRANDES ---
    t.push_back({ {{1,1,1,1},{1,0,0,1},{1,0,0,1},{1,1,1,1}}, '#' });  // carré 4x4 vide
    t.push_back({ {{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1}}, '#' }); // cadre 5x5
    t.push_back({ {{1,1,1,1},{1,0,0,1},{1,1,1,1}}, '#' });    // cadre ouvert
    t.push_back({ {{1,1,1,1},{0,1,1,0},{1,1,1,1}}, '#' });    // double ligne

    // --- PONTS ET ARCHES ---
    t.push_back({ {{1,1,1},{1,0,1}}, '#' });                  // arche 3x2
    t.push_back({ {{1,1,1,1},{1,0,0,1}}, '#' });              // arche large
    t.push_back({ {{1,1,1},{0,0,1},{1,1,1}}, '#' });          // pont asymétrique
    t.push_back({ {{1,1,1},{1,0,0},{1,1,1}}, '#' });          // pont inversé

    // --- TRIANGLES ET FORMES POINTUES ---
    t.push_back({ {{1,1,1},{0,1,0}}, '#' });                  // triangle haut
    t.push_back({ {{0,1,0},{1,1,1},{1,1,1}}, '#' });          // triangle bas
    t.push_back({ {{1,1,1},{1,1,0}}, '#' });                  // triangle coin
    t.push_back({ {{0,1,0},{1,1,1},{0,1,0}}, '#' });          // losange

    // --- DIAGONALES ET LIGNES BRISÉES ---
    t.push_back({ {{1,0,0},{1,1,0},{0,1,1},{0,0,1}}, '#' });  // diagonale descendante
    t.push_back({ {{0,0,1},{0,1,1},{1,1,0},{1,0,0}}, '#' });  // diagonale inverse
    t.push_back({ {{1,1,0,1,1}}, '#' });                      // ligne cassée

    // --- FIGURES PLEINES OU SYMÉTRIQUES ---
    t.push_back({ {{1,1,1},{1,1,1},{1,1,1}}, '#' });          // carré plein 3x3
    t.push_back({ {{0,1,0},{1,1,1},{0,1,0},{0,1,0}}, '#' });  // croix allongée
    t.push_back({ {{1,1,1},{0,1,0},{1,1,1},{0,1,0}}, '#' });  // croix 4x3
    t.push_back({ {{1,0,1},{1,1,1},{1,0,1}}, '#' });          // étoile pleine

    // --- FORMES COMPLEXES AJOUTÉES (pour atteindre 96) ---
    t.push_back({ {{1,1,0},{1,1,1},{0,1,1}}, '#' });          // bloc asymétrique
    t.push_back({ {{0,1,1},{1,1,1},{1,1,0}}, '#' });          // bloc miroir
    t.push_back({ {{1,0,1,0},{1,1,1,1}}, '#' });              // pont brisé
    t.push_back({ {{1,1,0,1},{0,1,1,0}}, '#' });              // X large
    t.push_back({ {{1,1,1,1,1},{0,1,0,1,0}}, '#' });          // ligne nervurée
    t.push_back({ {{1,1,0,1,1},{0,1,1,1,0}}, '#' });          // X étendu
    t.push_back({ {{1,0,1},{1,1,1},{0,1,0}}, '#' });          // étoile tordue
    t.push_back({ {{1,0,1},{1,1,0},{1,1,1}}, '#' });          // bloc semi-plein
    t.push_back({ {{0,1,1,0},{1,1,1,1},{0,1,1,0}}, '#' });    // bloc central
    t.push_back({ {{1,1,1,1},{1,1,1,1}}, '#' });              // rectangle plein 4x2
    t.push_back({ {{1,1,1,0},{0,1,1,1}}, '#' });              // Z incurvé
    t.push_back({ {{1,0,1,0,1},{0,1,1,1,0}}, '#' });          // étoile 5x2
    t.push_back({ {{1,1,1,1,1},{1,0,0,0,1}}, '#' });          // rectangle percé

    return t;
}
