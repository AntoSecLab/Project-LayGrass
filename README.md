# 🌿 LayGrass — Jeu de placement stratégique en C++

LayGrass est un jeu de stratégie en C++ basé sur la pose de tuiles, la gestion de bonus et la construction de zones continues. Le projet repose sur plusieurs classes (Jeu, Plateau, Joueur, Tuile) qui orchestrent la logique complète : tours, placements, bonus, scoring et détermination du vainqueur.

---

## 🎮 Fonctionnement général

### 🧠 Classe **Jeu** — Cœur de la logique
- **Jeu()** : initialise un plateau vide et aucun joueur.
- **lancer()** : exécute toute la séquence du jeu.
- **initialiserJoueurs()** : saisie des joueurs, symboles et couleurs.
- **initialiserPlateau()** : crée un plateau 20×20 ou 30×30 + placement aléatoire des bonus (E, P, V).
- **initialiserTuiles()** : génère la pile de tuiles depuis le catalogue.
- **placerTuilesDepart()** : chaque joueur place sa tuile de départ.
- **jouerTours()** : boucle principale des tours.
- **tourJoueur()** : choix de tuile, rotation/miroir, placement, bonus.
- **choisirTuilePourJoueur()** : pioche ou choix parmi 5 tuiles via coupon.
- **appliquerBonusApresPose()** : applique E (+coupon), P (pierres), V (vol).
- **afficherVainqueur()** : calcule score final (plus grand carré + nombre de cases).

---

## 🧱 Classe **Plateau** — Structure du terrain
- **Plateau(taille)** : crée la grille.
- **afficher()** : affiche plateau, bonus, pierres, symboles.
- **placerTuile()** : pose une tuile sur la grille.
- **placerPierre()** : pose une pierre bloquante.
- **peutPlacerTuile()** : vérifie validité du placement (limites, chevauchement, contact).
- **placerCasesBonus()** : place E, P, V aléatoirement.
- **appliquerBonusPour()** : détecte les bonus capturés.
- **compterCases()** : compte les cases d’un joueur.
- **plusGrandCarre()** : calcule la plus grande zone carrée continue.
- **getGrille()** : retourne la grille.

---

## 🧩 Tuiles & transformations (Tuile.cpp)
- **creerCatalogueTuiles()** : génère toutes les formes disponibles.
- **rotationDroite()** : rotation 90°.
- **miroirHorizontal()** : symétrie horizontale.

---

## 👤 Joueur (Joueur.cpp)
Stocke :
- nom  
- symbole  
- coupons  
- position de départ  
- couleur ANSI  

---

## 🎨 Couleurs (Couleurs.cpp)
- **couleurPourIndex()** : attribue automatiquement une couleur à chaque joueur.

---

## 🏁 Résumé des rôles

| Rôle | Fonctions clés |
|------|----------------|
| Démarrage | lancer(), initialiserJoueurs(), initialiserPlateau() |
| Plateau | placerTuile(), peutPlacerTuile(), afficher() |
| Tuiles | rotationDroite(), miroirHorizontal(), creerCatalogueTuiles() |
| Tours | jouerTours(), tourJoueur() |
| Bonus | appliquerBonusApresPose(), appliquerBonusPour() |
| Score | compterCases(), plusGrandCarre(), afficherVainqueur() |

---

## 🧾 Conclusion

LayGrass propose un système complet de jeu de placement : gestion des tuiles, bonus, interactions entre joueurs, scoring avancé et affichage dynamique. Le code est structuré autour de classes claires permettant une extension facile et une bonne lisibilité.

