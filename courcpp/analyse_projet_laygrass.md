# Analyse Détaillée du Projet LayGrass

## 📋 Vue d'ensemble du projet

**Nom du projet**: Laying Grass (Jeu de pose de tuiles)
**Inspiré de**: "The Devil's Plan" (Netflix, épisode 8)
**Durée**: 2 semaines
**Groupe**: Maximum 2 étudiants
**Date limite**: 13 novembre 2025, 23:59

## 🎯 Objectifs du jeu

Les joueurs placent des tuiles d'herbe sur un plateau pour étendre leur territoire avec l'objectif de créer le **plus grand carré continu**.

### Configuration de base:
- **Nombre de joueurs**: 2 à 9
- **Taille du plateau**:
  - 20x20 pour 2-4 joueurs
  - 30x30 pour 5-9 joueurs
- **Durée**: 9 tours (9 tuiles par joueur)
- **Tuiles disponibles**: 10.67 tuiles par joueur (arrondi), ex: 43 pour 4 joueurs

### Condition de victoire:
1. **Critère principal**: Plus grand carré (ex: 7x7)
2. **Critère secondaire**: En cas d'égalité, nombre total de cases du territoire

---

## 📊 Grille d'évaluation (Total: 100 points)

| Fonctionnalité | Points | Status Implementation |
|----------------|--------|----------------------|
| **Display and graphic rendering** | 15 | ✅ Implémenté |
| **User input management** | 5 | ✅ Implémenté |
| **Initial setup** | 7 | ✅ Implémenté |
| **Tile rotation and positioning** | 18 | ✅ Implémenté |
| **Tile exchange selection** | 6 | ❌ NON implémenté |
| **Queue process** | 5 | ⚠️ Partiellement implémenté |
| **Final 1x1 grass tile** | 3 | ❌ NON implémenté |
| **Bonus square capture** | 6 | ❌ NON implémenté |
| **Stone bonus use and removal** | 7 | ❌ NON implémenté |
| **Robbery bonus use** | 14 | ❌ NON implémenté |
| **Victory conditions** | 14 | ✅ Implémenté |

**Score estimé actuel**: ~45/100 points

---

## ✅ Fonctionnalités déjà implémentées

### 1. Architecture du code (Bonne structure OOP)

```
Fichiers principaux:
├── main.cpp          - Point d'entrée
├── Jeu.cpp/hpp       - Gestionnaire principal du jeu
├── Joueur.hpp        - Structure du joueur
├── Plateau.cpp/hpp   - Gestion du plateau
├── Tuile.cpp/hpp     - Gestion des tuiles
└── Couleurs.hpp      - Gestion des couleurs ANSI
```

### 2. Display and graphic rendering (15 pts) ✅

**Implémenté:**
- Affichage du plateau avec coordonnées (A-T pour colonnes, 1-20 pour lignes)
- Coloration des tuiles par joueur (codes ANSI)
- Affichage des tuiles avec des blocs colorés (██)
- Fonction `afficherAvecApercu()` pour preview du placement

**Code pertinent:**
```cpp
// Plateau.cpp:13-34
void Plateau::afficher() const;
void Plateau::afficherAvecApercu(...) const;
```

### 3. User input management (5 pts) ✅

**Implémenté:**
- Saisie du nombre de joueurs
- Saisie des noms des joueurs
- Saisie des positions (ligne + colonne)
- Validation des entrées avec gestion d'erreur
- Menu de transformation (R)otation / (M)iroir / (P)lacer

**Code pertinent:**
```cpp
// Jeu.cpp:33-57 - initialiserJoueurs()
// Jeu.cpp:184-210 - Boucle R/M/P
```

### 4. Initial setup (7 pts) ✅

**Implémenté:**
- Attribution automatique des symboles (A, B, C...)
- Attribution automatique des couleurs
- Placement des tuiles de départ (1x1)
- Distribution d'un coupon d'échange par joueur
- Adaptation de la taille du plateau (20x20 ou 30x30)

**Code pertinent:**
```cpp
// Jeu.cpp:33-57 - initialiserJoueurs()
// Jeu.cpp:62-65 - initialiserPlateau()
// Jeu.cpp:85-124 - placerTuilesDepart()
```

### 5. Tile rotation and positioning (18 pts) ✅

**Implémenté:**
- Rotation de 90° vers la droite
- Miroir horizontal
- Validation du placement (ne peut pas chevaucher)
- Validation que la tuile touche le territoire du joueur
- Validation que la tuile ne touche pas le territoire d'un autre joueur
- Gestion du dépassement du plateau

**Code pertinent:**
```cpp
// Tuile.cpp:6-27 - rotationDroite() et miroirHorizontal()
// Plateau.cpp:45-85 - peutPlacerTuile()
// Plateau.cpp:88-98 - placerTuile()
```

### 6. Victory conditions (14 pts) ✅

**Implémenté:**
- Algorithme de recherche du plus grand carré (programmation dynamique)
- Comptage des cases par joueur
- Comparaison avec critères primaire et secondaire
- Affichage du vainqueur

**Code pertinent:**
```cpp
// Plateau.cpp:101-118 - plusGrandCarre() (DP algorithm)
// Plateau.cpp:120-126 - compterCases()
// Jeu.cpp:241-266 - afficherVainqueur()
```

---

## ❌ Fonctionnalités manquantes (55 points)

### 1. Tile exchange selection (6 pts) ❌

**Ce qui doit être implémenté:**
- Le joueur peut utiliser un coupon pour choisir parmi les 5 prochaines tuiles
- La tuile choisie devient la tuile du joueur actuel
- La tuile suivante (après celle choisie) devient la première de la file
- Les tuiles précédant la tuile choisie reviennent à la fin de la file

**Exemple:**
```
File actuelle: [A, B, C, D, E, F, G, H]
Joueur utilise un coupon et choisit D
→ Joueur reçoit D
→ File devient: [E, F, G, H, A, B, C]
```

**Travail à faire:**
- Ajouter menu "Utiliser un coupon d'échange? (O/N)"
- Afficher les 5 prochaines tuiles
- Permettre la sélection (1-5)
- Réorganiser la file

### 2. Queue process (5 pts) ⚠️

**Actuellement implémenté:**
- Génération aléatoire de tuiles (11 * nbJoueurs)
- Distribution FIFO de base

**Ce qui manque:**
- Le sujet mentionne "predetermined (but random) order" - il faut générer TOUTES les 96 tuiles
- Actuellement seulement ~23 formes sont dans le catalogue
- Besoin d'ajouter les 73 formes manquantes

**Travail à faire:**
- Compléter le catalogue à 96 tuiles uniques dans `Tuile.cpp`
- Générer la file complète au début (96 tuiles mélangées)
- Prendre seulement les premiers 10.67 * nbJoueurs tuiles

### 3. Final 1x1 grass tile (3 pts) ❌

**Ce qui doit être implémenté:**
À la fin des 9 tours, les joueurs peuvent:
- Dépenser un coupon d'échange pour acheter une tuile 1x1
- Placer cette tuile où ils veulent sur leur territoire
- Répéter autant de fois qu'ils ont de coupons

**Travail à faire:**
```cpp
void Jeu::phaseFinale1x1() {
    for (auto& j : joueurs) {
        while (j.coupons > 0) {
            // Demander si le joueur veut acheter un 1x1
            // Si oui: décrémenter coupon et placer 1x1
        }
    }
}
```

### 4. Bonus square capture (6 pts) ❌

**Ce qui doit être implémenté:**

Les bonus sont activés quand un joueur place des tuiles sur les **4 directions cardinales** autour d'un bonus.

**Types de bonus:**
- **Tile exchange** (E): +1 coupon d'échange
  - Quantité: 1.5 * nbJoueurs (arrondi supérieur)
- **Stone** (S): Placer une pierre immédiatement
  - Quantité: 0.5 * nbJoueurs (arrondi supérieur)
- **Robbery** (R): Voler une tuile d'un autre joueur
  - Quantité: 1 * nbJoueurs

**Distribution:**
- Positionnés aléatoirement au début
- Pas contre un bord
- Pas contre un autre bonus
- Peuvent être recouverts (et perdus)

**Travail à faire:**
1. Étendre `Plateau` pour gérer les cases spéciales:
```cpp
// Dans Plateau.hpp
struct CaseBonus {
    int ligne, colonne;
    char type; // 'E', 'S', 'R'
    bool captured = false;
};
std::vector<CaseBonus> bonus;
```

2. Générer les bonus à l'initialisation
3. Vérifier la capture après chaque placement
4. Afficher les bonus sur le plateau

### 5. Stone bonus use and removal (7 pts) ❌

**Ce qui doit être implémenté:**

**Placement de pierre:**
- Doit être utilisé immédiatement après acquisition
- Le joueur choisit une case vide
- Une pierre 'X' est placée
- Les autres joueurs ne peuvent pas placer de tuiles sur une pierre
- Les pierres ne comptent dans le territoire de personne

**Retrait de pierre:**
- Coûte 1 coupon d'échange
- Retire la pierre, case redevient vide

**Travail à faire:**
```cpp
// Dans Plateau.hpp
void placerPierre(int ligne, int colonne);
void retirerPierre(int ligne, int colonne);

// Marquer les cases avec 'X' pour les pierres
// Modifier peutPlacerTuile() pour refuser les pierres
```

### 6. Robbery bonus use (14 pts) ❌

**Ce qui doit être implémenté:**

C'est le bonus le plus complexe (14 points!)

**Fonctionnement:**
- Doit être utilisé immédiatement après acquisition
- Le joueur choisit une tuile d'un adversaire
- Cette tuile change de propriétaire
- La tuile volée doit rester connectée au territoire du voleur
- Le vol peut fragmenter le territoire de la victime

**Défis:**
1. Identifier toutes les tuiles d'un joueur
2. Permettre la sélection d'une tuile spécifique
3. Vérifier que le vol est valide (connectivité)
4. Mettre à jour le plateau

**Travail à faire:**
```cpp
void Jeu::utiliserBonusVol(Joueur& voleur) {
    // 1. Afficher le plateau
    // 2. Lister les joueurs adverses
    // 3. Choisir un adversaire
    // 4. Choisir une position sur le territoire de l'adversaire
    // 5. Vérifier la validité
    // 6. Transférer la case
}
```

---

## 🏗️ Architecture suggérée pour les ajouts

### Structure de données à ajouter

```cpp
// Dans Jeu.hpp
struct CaseBonus {
    int ligne, colonne;
    char type;  // 'E'=exchange, 'S'=stone, 'R'=robbery
    bool captured;
};

// Dans Plateau.hpp
std::vector<CaseBonus> bonus;
std::vector<std::pair<int,int>> pierres;  // positions des pierres

// Nouvelles méthodes
void genererBonus(int nbJoueurs);
bool verifierCaptureBonus(int ligne, int col, char symbole);
void placerPierre(int ligne, int colonne);
bool estPierre(int ligne, int colonne) const;
```

### Ordre d'implémentation recommandé

**Phase 1 (Priorité haute - 28 points):**
1. Queue process complet (5 pts) - Ajouter 73 tuiles
2. Bonus square capture (6 pts) - Base des bonus
3. Stone bonus (7 pts) - Plus simple que robbery
4. Tile exchange selection (6 pts) - Important pour le gameplay
5. Final 1x1 (3 pts) - Rapide à implémenter

**Phase 2 (Priorité moyenne - 14 points):**
6. Robbery bonus (14 pts) - Le plus complexe

---

## 🔧 Analyse technique de l'implémentation actuelle

### Points forts:
1. **Architecture claire** - Séparation des responsabilités (MVC-like)
2. **Code propre** - Bonne utilisation des const, références
3. **Algorithmique solide** - DP pour le plus grand carré
4. **UI colorée** - Bonne expérience utilisateur CLI
5. **Gestion d'erreurs** - Validation des entrées

### Points à améliorer:
1. **Catalogue de tuiles incomplet** - 23/96 formes
2. **Pas de gestion des bonus** - 27 points manquants
3. **Système de coupons non utilisé** - Implémenté mais pas fonctionnel
4. **Pas de phase finale** - 3 points perdus

---

## 📝 Checklist de complétion

### Fonctionnalités de base (déjà fait)
- [x] Affichage du plateau
- [x] Gestion des joueurs (noms, couleurs)
- [x] Placement de tuiles de départ
- [x] Rotation et miroir des tuiles
- [x] Validation du placement
- [x] Calcul du vainqueur

### Fonctionnalités manquantes
- [ ] Compléter le catalogue à 96 tuiles
- [ ] Système d'échange de tuiles (coupon)
- [ ] Phase finale 1x1
- [ ] Génération des bonus sur le plateau
- [ ] Capture des bonus
- [ ] Bonus "Tile exchange"
- [ ] Bonus "Stone" (placement)
- [ ] Bonus "Stone" (retrait avec coupon)
- [ ] Bonus "Robbery"

### Documentation (livrable)
- [ ] Documentation utilisateur
- [ ] Documentation technique
- [ ] Commentaires de code
- [ ] Présentation PowerPoint

---

## 📦 Livrables attendus

**Format**: ZIP contenant:
1. **Code source** - Tous les fichiers .cpp, .hpp
2. **Documentation utilisateur** - Comment jouer, règles
3. **Documentation technique** - Architecture, choix d'implémentation
4. **Présentation PowerPoint** - Aspects techniques pour la démo orale

**Démo orale:**
- Présentation du projet
- Démonstration en direct
- Explication des choix techniques

---

## 🎓 Compétences C++ utilisées

### Concepts du cours appliqués:

**Chapitre 2 - Classes et Objets:**
- Classes `Jeu`, `Plateau`
- Structs `Joueur`, `Tuile`, `CaseBonus`
- Encapsulation (private/public)
- Constructeurs

**Chapitre 3 - Pointeurs et Références:**
- Passage par référence (`Joueur& j`)
- Références const (`const vector<vector<int>>& forme`)

**Chapitre 4 - Surcharge d'opérateurs:**
- Potentiel: surcharger `operator<<` pour Plateau
- Potentiel: surcharger `operator==` pour Tuile

**Chapitre 5 - Héritage:**
- Potentiel: `BonusExchange`, `BonusStone`, `BonusRobbery` héritent de `Bonus`

**Chapitre 6 - Polymorphisme:**
- Potentiel: méthode virtuelle `Bonus::activer()`

**Chapitre 7 - STL et Templates:**
- `std::vector` - Omniprésent
- `std::string`
- Algorithmes: rotation de matrice
- Potentiel: `std::map<char, Couleur>`

---

## 💡 Suggestions d'amélioration

### Pour gagner des points supplémentaires:

1. **Qualité du code:**
   - Ajouter des commentaires Doxygen
   - Séparer la logique métier de l'affichage
   - Utiliser des smart pointers si pertinent

2. **Robustesse:**
   - Try-catch pour les erreurs critiques
   - Validation exhaustive des entrées
   - Gestion de tous les cas limites

3. **Expérience utilisateur:**
   - Affichage des prochaines tuiles
   - Historique des actions
   - Statistiques en temps réel
   - Système d'aide in-game

4. **Documentation:**
   - Diagrammes UML
   - Schémas d'architecture
   - Exemples de jeu commentés

---

## 🚀 Plan d'action pour compléter le projet

### Semaine 1 (Priorité haute - 28 points)
**Jour 1-2:** Queue process + catalogue complet (5 pts)
**Jour 3-4:** Bonus square capture + affichage (6 pts)
**Jour 5:** Stone bonus placement/retrait (7 pts)
**Jour 6:** Tile exchange selection (6 pts)
**Jour 7:** Final 1x1 grass tile (3 pts)

### Semaine 2 (Finalisation)
**Jour 8-9:** Robbery bonus (14 pts)
**Jour 10-11:** Tests et débogage
**Jour 12-13:** Documentation (utilisateur + technique)
**Jour 14:** Présentation PowerPoint + répétition démo

---

## 📊 Estimation finale

**Score actuel:** ~45/100

**Après implémentation complète:**
- Fonctionnalités: 100/100
- Qualité du code: Bonus potentiel
- Documentation: Bonus potentiel

**Cible réaliste:** 85-95/100 (avec bonne documentation)

**Score maximum:** 100/100 (code parfait + doc excellente + démo impeccable)

---

## 🔍 Conclusion

L'implémentation actuelle est une **excellente base** avec:
- Architecture solide
- Code propre et lisible
- Fonctionnalités de base bien implémentées

**Principales lacunes:**
- Système de bonus (27 points)
- Système d'échange de tuiles (6 points)
- Catalogue incomplet (impact sur 5 points)
- Phase finale (3 points)

**Priorité absolue:** Implémenter le système de bonus (capture + 3 types) pour récupérer 27 points.

Avec 2 semaines de travail, le projet peut facilement atteindre **90+/100** avec une bonne organisation.
