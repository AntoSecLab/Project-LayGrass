#ifndef JOUEUR_HPP
#define JOUEUR_HPP

#include <string>

// Structure simple pour représenter un joueur
struct Joueur {
    std::string nom;
    char        symbole;
    int         coupons;
    int         ligneDepart;
    int         colonneDepart;
    std::string couleurCode;  
    std::string couleurNom;   
};

#endif

