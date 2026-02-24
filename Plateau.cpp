#include "Plateau.hpp"
#include "Couleurs.hpp"    // couleurs ANSI
#include <iostream>
#include <string>
#include <cstdlib>         // rand()
#include <vector>
using namespace std;

Plateau::Plateau(int taille) {
    grille = vector<vector<char>>(taille, vector<char>(taille, '.'));
}

// ----------------------------------------------------
// Affiche le plateau
// ----------------------------------------------------
void Plateau::afficher() const {
    cout << "   ";
    for (int c = 0; c < (int)grille[0].size(); ++c)
        cout << (char)('A' + c) << ' ';
    cout << "\n";

    for (int r = 0; r < (int)grille.size(); ++r) {
        if (r < 9) cout << " " << r+1 << " ";
        else       cout << r+1 << " ";

        for (char cell : grille[r]) {
            if (cell == '.') {
                cout << ". ";
            }
            else if (cell == 'E') {
                cout << COULEUR_JAUNE << "E" << COULEUR_RESET << ' ';
            }
            else if (cell == 'P') {
                cout << COULEUR_GRIS << "P" << COULEUR_RESET << ' ';
            }
            else if (cell == 'V') {
                cout << COULEUR_VERT << "V" << COULEUR_RESET << ' ';
            }
            else if (cell == 'X') {
                cout << COULEUR_GRIS << "X" << COULEUR_RESET << ' ';
            }
            else {
                cout << couleurPourSymbole(cell) << cell << COULEUR_RESET << ' ';
            }
        }
        cout << "\n";
    }
}

int Plateau::getTaille() const {
    return (int)grille.size();
}

const std::vector<std::vector<char>>& Plateau::getGrille() const {
    return grille;
}

// ----------------------------------------------------
// Vérifie si une tuile peut être posée
// ----------------------------------------------------
bool Plateau::peutPlacerTuile(const std::vector<std::vector<int>>& forme,
                              int ligne, int colonne,
                              char symboleJoueur,
                              bool doitToucherTerritoire) const
{
    int h = (int)forme.size();
    int w = (int)forme[0].size();
    int H = (int)grille.size();
    int W = (int)grille[0].size();
    bool touche = false;

    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            if (forme[i][j] == 0) continue;

            int r = ligne + i;
            int c = colonne + j;

            if (r < 0 || r >= H || c < 0 || c >= W) return false;
            if (grille[r][c] != '.') return false;

            int dr[4] = {-1, 1, 0, 0};
            int dc[4] = { 0, 0,-1, 1};
            for (int k = 0; k < 4; ++k) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr>=0 && nr<H && nc>=0 && nc<W) {
                    char voisin = grille[nr][nc];
                    if (voisin == symboleJoueur) touche = true;

                    // interdit : autre joueur ou pierre
                    if (voisin != '.' &&
                        voisin != symboleJoueur &&
                        voisin != 'E' && voisin != 'P' && voisin != 'V')
                    {
                        return false;
                    }
                }
            }
        }
    }

    if (doitToucherTerritoire && !touche) return false;
    return true;
}

// ----------------------------------------------------
// Pose effectivement la tuile
// ----------------------------------------------------
void Plateau::placerTuile(const std::vector<std::vector<int>>& forme,
                          int ligne, int colonne,
                          char symboleJoueur)
{
    int h = (int)forme.size();
    int w = (int)forme[0].size();
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (forme[i][j] == 1)
                grille[ligne + i][colonne + j] = symboleJoueur;
}

// ----------------------------------------------------
// Plus grand carré appartenant à un joueur
// ----------------------------------------------------
int Plateau::plusGrandCarre(char symboleJoueur) const {
    int H = (int)grille.size(), W = (int)grille[0].size();
    vector<vector<int>> dp(H, vector<int>(W, 0));
    int best = 0;

    for (int i = 0; i < H; ++i)
        for (int j = 0; j < W; ++j)
            if (grille[i][j] == symboleJoueur) {
                if (i == 0 || j == 0) dp[i][j] = 1;
                else {
                    int a = dp[i-1][j], b = dp[i][j-1], c = dp[i-1][j-1];
                    int m = a; if (b < m) m = b; if (c < m) m = c;
                    dp[i][j] = 1 + m;
                }
                if (dp[i][j] > best) best = dp[i][j];
            }
    return best;
}

int Plateau::compterCases(char symboleJoueur) const {
    int cpt = 0;
    for (const auto &ligne : grille)
        for (char cell : ligne)
            if (cell == symboleJoueur) ++cpt;
    return cpt;
}

// ----------------------------------------------------
// Place aléatoirement les cases bonus (E, P, V)
// ----------------------------------------------------
void Plateau::placerCasesBonus(int nbEchange, int nbPierre, int nbVole) {
    int H = (int)grille.size();
    int W = (int)grille[0].size();

    auto caseValide = [&](int r, int c) -> bool {
        if (r <= 0 || r >= H-1 || c <= 0 || c >= W-1) return false;
        if (grille[r][c] != '.') return false;
        return true;
    };

    auto poserBonus = [&](char symbole, int nb) {
        int essaisMax = 10000;
        while (nb > 0 && essaisMax-- > 0) {
            int r = rand() % H;
            int c = rand() % W;
            if (caseValide(r,c)) {
                grille[r][c] = symbole;
                nb--;
            }
        }
    };

    poserBonus('E', nbEchange);
    poserBonus('P', nbPierre);
    poserBonus('V', nbVole);

    int cE = 0, cP = 0, cV = 0;
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            if (grille[r][c] == 'E') ++cE;
            else if (grille[r][c] == 'P') ++cP;
            else if (grille[r][c] == 'V') ++cV;
        }
    }
    cout << "[INFO] Bonus places sur le plateau :\n"
         << "E=" << cE << " / Donne 1 coupon pour echanger une tuile plus tard\n"
         << "P=" << cP << " / Permet de poser une pierre 'X' sur le plateau\n"
         << "V=" << cV << " / Permet de voler une tuile adverse\n";
}

/* ----------------------------------------------------------------
   Affiche la grille avec un APERÇU de la tuile à (ligne, colonne).
-------------------------------------------------------------------*/
void Plateau::afficherAvecApercu(const std::vector<std::vector<int>>& forme,
                                 int ligne, int colonne,
                                 const std::string& couleurCode,
                                 char /*symboleJoueur*/) const
{
    int H = (int)grille.size();
    int W = (int)grille[0].size();
    int h = (int)forme.size();
    int w = (int)forme[0].size();

    cout << "   ";
    for (int c = 0; c < W; ++c) cout << (char)('A' + c) << ' ';
    cout << "\n";

    for (int r = 0; r < H; ++r) {
        if (r < 9) cout << " " << r+1 << " ";
        else       cout << r+1 << " ";

        for (int c = 0; c < W; ++c) {
            bool dessine = false;
            bool conflit = false;

            int fr = r - ligne;
            int fc = c - colonne;
            if (fr >= 0 && fr < h && fc >= 0 && fc < w && forme[fr][fc] == 1) {
                dessine = true;
                if (grille[r][c] != '.') conflit = true;
            }

            if (dessine) {
                if (conflit) {
                    cout << "\033[31m" << "██" << COULEUR_RESET << ' ';
                } else {
                    cout << couleurCode << "██" << COULEUR_RESET << ' ';
                }
            } else {
                char cell = grille[r][c];
                if (cell == '.') {
                    cout << ". ";
                }
                else if (cell == 'E') {
                    cout << COULEUR_JAUNE << "E" << COULEUR_RESET << ' ';
                }
                else if (cell == 'P') {
                    cout << COULEUR_GRIS << "P" << COULEUR_RESET << ' ';
                }
                else if (cell == 'V') {
                    cout << COULEUR_VERT << "V" << COULEUR_RESET << ' ';
                }
                else if (cell == 'X') {
                    cout << COULEUR_GRIS << "X" << COULEUR_RESET << ' ';
                }
                else {
                    cout << couleurPourSymbole(cell) << cell << COULEUR_RESET << ' ';
                }
            }
        }
        cout << "\n";
    }
}

// ----------------------------------------------------
// Cherche les bonus entourés par symboleJoueur
// ----------------------------------------------------
ResultatBonus Plateau::appliquerBonusPour(char symboleJoueur) {
    ResultatBonus res{0,0,0};
    int H = (int)grille.size();
    int W = (int)grille[0].size();

    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c) {
            char cell = grille[r][c];
            if (cell != 'E' && cell != 'P' && cell != 'V')
                continue;

            int rHaut = r - 1;
            int rBas  = r + 1;
            int cG    = c - 1;
            int cD    = c + 1;

            if (rHaut < 0 || rBas >= H || cG < 0 || cD >= W) {
                continue;
            }

            if (grille[rHaut][c] == symboleJoueur &&
                grille[rBas][c]  == symboleJoueur &&
                grille[r][cG]    == symboleJoueur &&
                grille[r][cD]    == symboleJoueur)
            {
                if (cell == 'E')      res.nbEchange++;
                else if (cell == 'P') res.nbPierre++;
                else if (cell == 'V') res.nbVole++;

                grille[r][c] = symboleJoueur;
            }
        }
    }

    return res;
}

// ----------------------------------------------------
// Pose une pierre 'X' sur une case vide
// ----------------------------------------------------
bool Plateau::placerPierre(int ligne, int colonne) {
    int H = (int)grille.size();
    int W = (int)grille[0].size();

    if (ligne < 0 || ligne >= H || colonne < 0 || colonne >= W)
        return false;

    if (grille[ligne][colonne] != '.')
        return false;

    grille[ligne][colonne] = 'X';
    return true;
}

// ----------------------------------------------------
// Voler une tuile adverse (bonus V)
// -> on recolorie toute la forme connectée
// ----------------------------------------------------
bool Plateau::volerTuile(int ligne, int colonne, char symboleVoleur) {
    int H = (int)grille.size();
    int W = (int)grille[0].size();

    if (ligne < 0 || ligne >= H || colonne < 0 || colonne >= W)
        return false;

    char cible = grille[ligne][colonne];

    // on refuse : vide, bonus, pierre, ou déjà nous
    if (cible == '.' || cible == 'E' || cible == 'P' || cible == 'V' ||
        cible == 'X' || cible == symboleVoleur)
        return false;

    char ancien = cible;
    if (ancien == symboleVoleur) return false;

    // composante connexe en 4-directions
    vector<pair<int,int>> pile;
    pile.push_back({ligne, colonne});
    grille[ligne][colonne] = symboleVoleur;

    int dr[4] = {-1,1,0,0};
    int dc[4] = {0,0,-1,1};

    while (!pile.empty()) {
        auto [r,c] = pile.back();
        pile.pop_back();

        for (int k=0;k<4;++k) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (nr>=0 && nr<H && nc>=0 && nc<W) {
                if (grille[nr][nc] == ancien) {
                    grille[nr][nc] = symboleVoleur;
                    pile.push_back({nr,nc});
                }
            }
        }
    }

    return true;
}
