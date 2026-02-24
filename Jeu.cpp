#include "Jeu.hpp"
#include "Tuile.hpp"         // creerCatalogueTuiles(), rotation/miroir
#include "Couleurs.hpp"      // codes couleur ANSI
#include <iostream>
#include <cstdlib>           // srand(), rand(), system("cls")
#include <ctime>             // time()
#include <limits>            // std::numeric_limits
#include <cctype>            // toupper
#include <string>            // std::string

using namespace std;

/* ================================================================
   🏁 CONSTRUCTEUR DU JEU
   ================================================================ */
Jeu::Jeu() : nbJoueurs(0), plateau(20) {}

/* ================================================================
   🚀 LANCE LE JEU COMPLET
   ================================================================ */
void Jeu::lancer() {
    srand((unsigned)time(nullptr));
    initialiserJoueurs();
    initialiserPlateau();
    initialiserTuiles();
    placerTuilesDepart();
    jouerTours(9);
    afficherVainqueur();
}

/* ================================================================
   👥 INITIALISATION DES JOUEURS
   ================================================================ */
void Jeu::initialiserJoueurs() {
    cout << "Combien de joueurs (2-9) ? ";
    cin >> nbJoueurs;
    if (nbJoueurs < 2) nbJoueurs = 2;
    if (nbJoueurs > 9) nbJoueurs = 9;

    joueurs.clear();

    for (int i = 0; i < nbJoueurs; ++i) {
        Joueur j;
        cout << "Nom du joueur " << i + 1 << " : ";
        cin >> j.nom;

        j.symbole       = 'A' + i;
        j.coupons       = 1;     // 1 coupon de base
        j.ligneDepart   = -1;
        j.colonneDepart = -1;

        // couleur automatique (code ANSI + libellé)
        couleurPourIndex(i, j.couleurCode, j.couleurNom);
        cout << "-> Couleur attribuee : "
             << j.couleurCode << j.couleurNom << COULEUR_RESET << "\n";

        joueurs.push_back(j);
    }
}

/* ================================================================
   INITIALISATION DU PLATEAU
   ================================================================ */
void Jeu::initialiserPlateau() {
    int taille = (nbJoueurs <= 4) ? 20 : 30;
    plateau = Plateau(taille);

    // Placement aléatoire des cases bonus
    int nbEchange   = (3 * nbJoueurs + 1) / 2; // ≈ 1,5 échange par joueur
    int nbPierre    = (nbJoueurs + 1) / 2;     // ≈ 0,5 pierre par joueur
    int nbBraquage  = nbJoueurs;               // 1 vol (V) par joueur

    plateau.placerCasesBonus(nbEchange, nbPierre, nbBraquage);
}

/* ================================================================
   INITIALISATION DES TUILES
   ================================================================ */
void Jeu::initialiserTuiles() {
    // Catalogue élargi (défini dans Tuile.cpp)
    toutesTuiles = creerCatalogueTuiles();
    fileTuiles.clear();

    int total = 11 * nbJoueurs;   // 11 tuiles par joueur
    for (int i = 0; i < total; ++i) {
        int idx = rand() % (int)toutesTuiles.size();
        fileTuiles.push_back(toutesTuiles[idx]);
    }
}

/* ================================================================
 PLACEMENT DES TUILES DE DÉPART
   ================================================================ */
void Jeu::placerTuilesDepart() {
    cout << "\n--- Placement des tuiles de depart ---\n\n";

    for (auto &j : joueurs) {
        plateau.afficher();

        cout << "Joueur " << j.nom << " (" << j.symbole << ")\n";
        cout << "\nLigne (1.." << plateau.getTaille() << ") : ";
        int r;
        cin >> r;

        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        cout << "Colonne (A.." << (char)('A' + plateau.getTaille() - 1) << ") : ";
        cin >> ws;     // 🔹 ignore les espaces / \n
        char c;
        cin >> c;
        c = toupper(c);

        int ligne = r - 1;
        int col   = c - 'A';
        vector<vector<int>> tuileDepart = {{1}}; // tuile 1x1

        bool ok = true;

        if (ligne < 0 || ligne >= plateau.getTaille()) {
            cout << "X Ligne hors plateau (" << r << ").\n";
            ok = false;
        }
        if (col < 0 || col >= plateau.getTaille()) {
            cout << "X Colonne hors plateau (" << c << ").\n";
            ok = false;
        }
        if (ok && plateau.getGrille()[ligne][col] != '.') {
            cout << "X Case deja occupee.\n";
            ok = false;
        }

        if (ok) {
            plateau.placerTuile(tuileDepart, ligne, col, j.symbole);
            j.ligneDepart   = ligne;
            j.colonneDepart = col;
        } else {
            cout << "->Position invalide : placement au centre.\n";
            int m = plateau.getTaille() / 2;
            plateau.placerTuile(tuileDepart, m, m, j.symbole);
            j.ligneDepart   = m;
            j.colonneDepart = m;
        }
    }
}

/* ================================================================
    GESTION DES TOURS DE JEU
   ================================================================ */
void Jeu::jouerTours(int nbTours) {
    cout << "\n--- Debut de la partie ---\n";
    for (int t = 0; t < nbTours; ++t) {
        cout << "\n===== TOUR " << t + 1 << " / " << nbTours << " =====\n";
        for (auto &j : joueurs) {
            if (fileTuiles.empty()) {
                cout << "Plus de tuiles.\n";
                return;
            }
            // 👉 on passe maintenant le numéro de tour (1..9)
            tourJoueur(j, t + 1);
        }
    }
}

/* ================================================================
   CHOIX / ÉCHANGE DE TUILE POUR UN JOUEUR
   ================================================================ */
Tuile Jeu::choisirTuilePourJoueur(Joueur& j) {
    // Sécurité : si la file est vide
    if (fileTuiles.empty()) {
        Tuile t;
        t.forme   = {{1}};
        t.symbole = '#';
        return t;
    }

    cout << "\nIl reste " << fileTuiles.size() << " tuiles dans la file.\n";
    cout << "Coupons d'echange disponibles : " << j.coupons << "\n";

    // S'il n'a pas de coupon ou trop peu de tuiles, pas d'échange possible
    if (j.coupons <= 0 || fileTuiles.size() == 1) {
        cout << "Pas d'echange possible : tu prends la premiere tuile.\n";
        Tuile t = fileTuiles.front();
        fileTuiles.erase(fileTuiles.begin());
        return t;
    }

    // On montre les 5 prochaines tuiles maximum
    int maxAffiche = (int)fileTuiles.size();
    if (maxAffiche > 5) maxAffiche = 5;

    // petite lambda pour afficher une tuile en couleur
    auto affTuileSimple = [&](const std::vector<std::vector<int>>& f) {
        const std::string BLOCK =
        #ifdef _WIN32
            std::string(2, char(219));
        #else
            "██";
        #endif

        for (const auto& ligne : f) {
            for (int v : ligne) {
                if (v == 1)
                    std::cout << j.couleurCode << BLOCK << COULEUR_RESET;
                else
                    std::cout << "  ";
            }
            std::cout << "\n";
        }
    };

    cout << "\nVoici les " << maxAffiche << " prochaines tuiles :\n";
    for (int i = 0; i < maxAffiche; ++i) {
        cout << "\nTuile " << (i+1) << " :\n";
        affTuileSimple(fileTuiles[i].forme);
    }

    // Demander si le joueur veut utiliser un coupon
    cout << "\nUtiliser un coupon pour choisir une de ces tuiles ? (O/N) : ";
    char rep;
    cin >> rep;
    rep = toupper(rep);

    if (rep != 'O') {
        // pas d'échange : on prend la 1ère tuile
        Tuile t = fileTuiles.front();
        fileTuiles.erase(fileTuiles.begin());
        return t;
    }

    // Il veut échanger : on consomme un coupon
    j.coupons--;
    cout << "Numero de la tuile choisie (1.." << maxAffiche << ") : ";
    int choix;
    cin >> choix;

    // on vérifie un peu la saisie
    if (choix < 1 || choix > maxAffiche) {
        cout << "Choix invalide, tu prendras finalement la premiere tuile.\n";
        Tuile t = fileTuiles.front();
        fileTuiles.erase(fileTuiles.begin());
        return t;
    }

    int idxChoisi = choix - 1;         // index dans le vecteur
    Tuile tuileChoisie = fileTuiles[idxChoisi];

    // On reconstruit la file :
    std::vector<Tuile> nouvelleFile;
    // 1) les tuiles après la tuile choisie
    for (size_t i = idxChoisi + 1; i < fileTuiles.size(); ++i) {
        nouvelleFile.push_back(fileTuiles[i]);
    }
    // 2) les tuiles avant la tuile choisie
    for (int i = 0; i < idxChoisi; ++i) {
        nouvelleFile.push_back(fileTuiles[i]);
    }

    fileTuiles = nouvelleFile;

    cout << "Tu as choisi la tuile " << choix
         << " (coupon utilise, il t'en reste " << j.coupons << ").\n";

    return tuileChoisie;
}

/* ================================================================
   TOUR D’UN JOUEUR  (avec numéro de tour + récap)
   ================================================================ */
void Jeu::tourJoueur(Joueur &j, int numeroTour) {
    // Efface l'écran (optionnel, plus lisible sur Windows)
    system("cls");

    cout << "\n=== TOUR GLOBAL " << numeroTour << " / 9 ===\n";
    cout << "Tour de " << j.nom << " (" << j.symbole << ")  "
         << j.couleurCode << "[" << j.couleurNom << "]" << COULEUR_RESET << "\n\n";
    plateau.afficher();

    // On récupère la tuile (classique ou via coupon d’échange)
    Tuile tuile = choisirTuilePourJoueur(j);
    auto forme  = tuile.forme;

    // Affiche une tuile en "carrés pleins" colorés (██)
    auto afficherTuile = [&](const std::vector<std::vector<int>>& f, const std::string& couleur) {
        const std::string BLOCK =
        #ifdef _WIN32
            std::string(2, char(219)); // '█' en CP437
        #else
            "██";                      // deux blocs UTF-8
        #endif

        for (const auto &ligne : f) {
            for (int v : ligne) {
                if (v == 1)
                    std::cout << couleur << BLOCK << COULEUR_RESET;
                else
                    std::cout << "  ";  // deux espaces pour l'alignement
            }
            std::cout << "\n";
        }
    };

    cout << "\nTuile actuelle :\n";
    afficherTuile(forme, j.couleurCode);

    // === Boucle de transformation R / M / P ===
    while (true) {
        cout << "(R)otation, (M)iroir, (P)lacer : ";
        char choix;
        if (!(cin >> choix)) {
            // en cas d'erreur d'entrée
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        choix = std::toupper(choix);

        if (choix == 'R') {
            forme = rotationDroite(forme);
            cout << "\nTuile apres rotation :\n";
            afficherTuile(forme, j.couleurCode);
        } else if (choix == 'M') {
            forme = miroirHorizontal(forme);
            cout << "\nTuile apres miroir :\n";
            afficherTuile(forme, j.couleurCode);
        } else if (choix == 'P') {
            // on sort de la boucle pour passer au placement
            break;
        } else {
            cout << "Entree invalide. Tape R, M ou P.\n";
        }
    }

    // On vide le reste de la ligne éventuelle
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Pour le récap : on mémorise la dernière position valide saisie
    int   derniereLigne  = -1;
    char  derniereCol    = '?';

    // === Saisie de la position de la tuile (avec répétition tant que ce n'est pas valide) ===
    bool placementOK = false;
    while (!placementOK) {

        cout << "\nLa position choisie correspond au COIN EN HAUT A GAUCHE de la tuile.\n";

        cout << "Ligne : ";
        int r;
        cin >> r;

        cout << "Colonne (A..) : ";
        cin >> ws;
        char c;
        cin >> c;
        c = std::toupper(c);

        int ligne = r - 1;
        int col   = c - 'A';

        // Test complet : doit toucher le territoire et ne pas dépasser / chevaucher
        bool okStrict = plateau.peutPlacerTuile(forme, ligne, col, j.symbole, true);

        if (okStrict) {
            // on calcule combien de cases a cette tuile (pour le récap)
            int nbCasesTuile = 0;
            for (const auto& l : forme)
                for (int v : l)
                    if (v == 1) nbCasesTuile++;

            // Placement accepté
            plateau.placerTuile(forme, ligne, col, j.symbole);
            cout << "Tuile placee !\n";

            // mémoriser pour le récap
            derniereLigne = r;
            derniereCol   = c;

            // Application des bonus éventuellement gagnés
            ResultatBonus gains = appliquerBonusApresPose(j);

            //  Réaffichage du plateau après tout
            cout << "\nPlateau apres toutes les actions de ce tour :\n";
            plateau.afficher();

            // === RÉCAPITULATIF DU TOUR ===
            cout << "\n----- RECAPITULATIF DU TOUR -----\n";
            cout << "Tour global : " << numeroTour << " / 9\n";
            cout << "Joueur     : " << j.nom << " (" << j.symbole << ")\n";
            cout << "Position   : " << derniereLigne << derniereCol << "\n";
            cout << "Tuile      : " << nbCasesTuile << " case(s), dimension "
                 << forme.size() << " x " << forme[0].size() << "\n";

            // Récap des bonus
            if (gains.nbEchange > 0 || gains.nbPierre > 0 || gains.nbVole > 0) {
                cout << "Bonus ce tour :\n";
                if (gains.nbEchange > 0)
                    cout << " - " << gains.nbEchange << " bonus ECHANGE (coupons)\n";
                if (gains.nbPierre > 0)
                    cout << " - " << gains.nbPierre << " bonus PIERRE\n";
                if (gains.nbVole > 0)
                    cout << " - " << gains.nbVole   << " bonus VOL\n";
            } else {
                cout << "Bonus ce tour : aucun.\n";
            }

            cout << "Coupons actuels : " << j.coupons << "\n";
            cout << "---------------------------------\n";

            placementOK = true;  // on sort de la boucle

        } else {
            // On re-teste SANS la contrainte "doit toucher ton territoire"
            bool okSansContact = plateau.peutPlacerTuile(forme, ligne, col, j.symbole, false);

            if (okSansContact) {
                // Le seul problème est qu'elle ne touche pas ton territoire
                cout << "La tuile ne touche pas votre territoire.\n";
                cout << "Elle doit etre adjacente (par un cote) a au moins une de vos cases.\n";
            } else {
                // Problème plus grave : dépasse du plateau, chevauche quelque chose, etc.
                cout << "Position invalide : la tuile depasse du plateau ou chevauche une case occupee.\n";
            }

            cout << "Choisissez une autre case pour cette meme tuile.\n\n";
        }
    }
}

/* ================================================================
    APPLICATION DES BONUS APRÈS UNE POSE
   ================================================================ */
ResultatBonus Jeu::appliquerBonusApresPose(Joueur& j) {
    // On demande au plateau quels bonus ce joueur vient de gagner
    ResultatBonus gains = plateau.appliquerBonusPour(j.symbole);

    //  On ré-affiche tout de suite le plateau pour bien voir :
    cout << "\nPlateau apres capture d'eventuels bonus :\n";
    plateau.afficher();

    // --- Bonus échange (E) : + coupons ---
    if (gains.nbEchange > 0) {
        j.coupons += gains.nbEchange;
        std::cout << "\nBonus ECHANGE : vous gagnez "
                  << gains.nbEchange << " coupon(s). Total = "
                  << j.coupons << "\n";
    }

    // --- Bonus pierre (P) : poser immédiatement des pierres ---
    for (int k = 0; k < gains.nbPierre; ++k) {
        std::cout << "\nBonus PIERRE : vous pouvez poser une pierre 'X' sur une case vide.\n";

        bool poseOK = false;
        while (!poseOK) {
            std::cout << "Ligne pour la pierre : ";
            int lr;
            std::cin >> lr;

            std::cout << "Colonne pour la pierre (A..) : ";
            std::cin >> ws;
            char cc;
            std::cin >> cc;
            cc = std::toupper(cc);

            int lig = lr - 1;
            int col = cc - 'A';

            if (plateau.placerPierre(lig, col)) {
                std::cout << "Pierre placee en (" << lr << "," << cc << ").\n";
                poseOK = true;

                // 🔄 On réaffiche le plateau après chaque pierre
                std::cout << "\nPlateau apres placement de la pierre :\n";
                plateau.afficher();

            } else {
                std::cout << "Position invalide (hors plateau ou case occupee), reessayez.\n";
            }
        }
    }

    // --- Bonus vol (V) : pour l'instant juste un message global dans le récap ---
    if (gains.nbVole > 0) {
        std::cout << "\nBonus VOL : "
                  << gains.nbVole
                  << " bonus de vol disponibles. (logique detaillee a implementer plus tard)\n";
    }

    return gains;
}

/* ================================================================
    AFFICHAGE DU VAINQUEUR
   ================================================================ */
void Jeu::afficherVainqueur() {
    cout << "\n=== FIN ===\n";
    plateau.afficher();

    int bestCarre = -1, bestCases = -1, gagnant = -1;

    for (int i = 0; i < nbJoueurs; ++i) {
        int c1 = plateau.plusGrandCarre(joueurs[i].symbole);
        int c2 = plateau.compterCases(joueurs[i].symbole);

        cout << joueurs[i].nom << " : carre " << c1 << "x" << c1
             << ", cases = " << c2 << "\n";

        if (c1 > bestCarre || (c1 == bestCarre && c2 > bestCases)) {
            bestCarre = c1;
            bestCases = c2;
            gagnant = i;
        }
    }

    if (gagnant != -1)
        cout << "\nVainqueur : " << joueurs[gagnant].nom
             << " avec un carre de " << bestCarre << " !\n";
    else
        cout << "Egalite.\n";
}
