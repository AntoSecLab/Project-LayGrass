#ifndef COULEURS_HPP
#define COULEURS_HPP

#include <string>

// ============================================================
// Codes ANSI pour les couleurs (affichage console)
// ============================================================

// Reset (remet la couleur normale)
#define COULEUR_RESET "\033[0m"

// Couleurs de base (texte coloré)
#define COULEUR_ROUGE   "\033[31m"
#define COULEUR_VERT    "\033[32m"
#define COULEUR_JAUNE   "\033[33m"
#define COULEUR_BLEU    "\033[34m"
#define COULEUR_MAGENTA "\033[35m"
#define COULEUR_CYAN    "\033[36m"
#define COULEUR_BLANC   "\033[37m"
#define COULEUR_GRIS    "\033[90m"

// ============================================================
// Attribution automatique des couleurs aux joueurs
// ============================================================

inline void couleurPourIndex(int index, std::string &code, std::string &nom) {
    switch (index % 8) {
        case 0: code = COULEUR_BLEU;    nom = "Bleu";    break;
        case 1: code = COULEUR_ROUGE;    nom = "Rouge";    break;
        case 2: code = COULEUR_VERT;   nom = "Vert";   break;
        case 3: code = COULEUR_JAUNE;   nom = "Jaune";   break;
        case 4: code = COULEUR_MAGENTA; nom = "Violet";  break;
        case 5: code = COULEUR_CYAN;    nom = "Cyan";    break;
        case 6: code = COULEUR_GRIS;    nom = "Gris";    break;
        default: code = COULEUR_BLANC;  nom = "Blanc";   break;
    }
}

// ============================================================
// Donne la couleur selon le symbole du joueur (A, B, C...)
// ============================================================

inline std::string couleurPourSymbole(char s) {
    switch (s) {
        case 'A': return COULEUR_BLEU;
        case 'B': return COULEUR_ROUGE;
        case 'C': return COULEUR_VERT;
        case 'D': return COULEUR_JAUNE;
        case 'E': return COULEUR_MAGENTA;
        case 'F': return COULEUR_CYAN;
        case 'G': return COULEUR_GRIS;
        case 'H': return COULEUR_BLANC;
        case 'I': return COULEUR_VERT;
        default:  return COULEUR_RESET;
    }
}

#endif
