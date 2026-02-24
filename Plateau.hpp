#ifndef PLATEAU_HPP
#define PLATEAU_HPP

#include <vector>
#include <iostream>
#include <string>   // pour std::string

// Résultat des bonus gagnés après un placement
struct ResultatBonus {
    int nbEchange;   // cases E -> coupons
    int nbPierre;    // cases P -> pierres à poser
    int nbVole;      // cases V -> vols à effectuer
};

class Plateau {
public:
    // Constructeur : crée un plateau carré "taille x taille"
    Plateau(int taille = 20);

    // Affiche le plateau normal
    void afficher() const;

    // Taille du plateau (nombre de lignes/colonnes)
    int getTaille() const;

    // Accès en lecture à la grille
    const std::vector<std::vector<char>>& getGrille() const;

    // Vérifie si une tuile peut être placée à (ligne, colonne)
    bool peutPlacerTuile(const std::vector<std::vector<int>>& forme,
                         int ligne, int colonne,
                         char symboleJoueur,
                         bool doitToucherTerritoire) const;

    // Place une tuile sur la grille (sans refaire les vérifications)
    void placerTuile(const std::vector<std::vector<int>>& forme,
                     int ligne, int colonne,
                     char symboleJoueur);

    // Calcule le plus grand carré appartenant à un joueur
    int plusGrandCarre(char symboleJoueur) const;

    // Compte le nombre de cases d'un joueur
    int compterCases(char symboleJoueur) const;

    // Place aléatoirement les cases bonus sur le plateau
    // - nbEchange  : nombre de cases "échange"   (E)
    // - nbPierre   : nombre de cases "pierre"    (P)
    // - nbVole     : nombre de cases "vol"       (V)
    void placerCasesBonus(int nbEchange, int nbPierre, int nbVole);

    // Affiche le plateau + un APERÇU de la tuile à (ligne, colonne)
    // Les cases de la tuile sont montrées en "██" avec la couleur du joueur.
    // Les collisions / placements invalides sont montrés en rouge.
    void afficherAvecApercu(const std::vector<std::vector<int>>& forme,
                            int ligne, int colonne,
                            const std::string& couleurCode,
                            char symboleJoueur) const;

    // Cherche les bonus entourés par symboleJoueur
    // et les transforme en territoire + retourne les gains
    ResultatBonus appliquerBonusPour(char symboleJoueur);

    // Pose une pierre 'X' sur une case vide
    bool placerPierre(int ligne, int colonne);

    // Voler une tuile adverse (Bonus V)
    bool volerTuile(int ligne, int colonne, char symboleVoleur);

private:
    // La grille : chaque case contient :
    //  '.' = vide
    //  'A'..'I' = territoire des joueurs
    //  'E' = bonus échange
    //  'P' = bonus pierre
    //  'V' = bonus vol
    //  'X' = pierre posée
    std::vector<std::vector<char>> grille;
};

#endif
