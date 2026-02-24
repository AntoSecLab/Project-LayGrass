#ifndef JEU_HPP
#define JEU_HPP

#include <vector>
#include <string>
#include "Joueur.hpp"
#include "Plateau.hpp"
#include "Tuile.hpp"

// ResultatBonus est défini dans Plateau.hpp (struct ResultatBonus)

class Jeu {
public:
    Jeu();
    void lancer();

private:
    int nbJoueurs;
    std::vector<Joueur> joueurs;
    Plateau plateau;
    std::vector<Tuile> toutesTuiles;
    std::vector<Tuile> fileTuiles;

    void initialiserJoueurs();
    void initialiserPlateau();
    void initialiserTuiles();
    void placerTuilesDepart();
    void jouerTours(int nbTours);

    // version à 2 paramètres : joueur + numéro du tour global
    void tourJoueur(Joueur& j, int numeroTour);

    // fonction utilisée pour choisir/échanger une tuile
    Tuile choisirTuilePourJoueur(Joueur& j);

    // applique les bonus après la pose et retourne les gains
    ResultatBonus appliquerBonusApresPose(Joueur& j);

    void afficherVainqueur();
};

#endif
