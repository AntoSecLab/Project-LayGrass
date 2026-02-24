# Exercices C++ - Progression par Niveaux

## Table des matières
- [Niveau 1 : Bases (Chapitre 1)](#niveau-1--bases-chapitre-1)
- [Niveau 2 : Classes simples (Chapitre 2)](#niveau-2--classes-simples-chapitre-2)
- [Niveau 3 : Gestion mémoire (Chapitre 3)](#niveau-3--gestion-mémoire-chapitre-3)
- [Niveau 4 : Projets intégrés](#niveau-4--projets-intégrés)

---

# NIVEAU 1 : Bases (Chapitre 1)

## Exercice 1.1 : Hello User (Facile)
**Objectifs :** Input/Output, string

### Énoncé
Créez un programme qui :
1. Demande le prénom et le nom de l'utilisateur
2. Demande son âge
3. Affiche un message de bienvenue personnalisé

**Exemple d'exécution :**
```
Entrez votre prénom : Alice
Entrez votre nom : Dupont
Entrez votre âge : 25
Bonjour Alice Dupont, vous avez 25 ans !
```

### Indices
- Utilisez `getline(cin, variable)` pour les noms (peuvent contenir des espaces)
- N'oubliez pas `cin.ignore()` après avoir lu l'âge si nécessaire

### Fichier à créer
`ex1_1_hello_user.cpp`

---

## Exercice 1.2 : Calculatrice simple (Facile)
**Objectifs :** Variables, opérateurs, fonctions

### Énoncé
Créez une calculatrice qui propose 4 fonctions :
- `add(a, b)` : addition
- `subtract(a, b)` : soustraction
- `multiply(a, b)` : multiplication
- `divide(a, b)` : division

Le programme demande deux nombres et l'opération à effectuer.

**Exemple d'exécution :**
```
Entrez le premier nombre : 10
Entrez le second nombre : 5
Opération (+, -, *, /) : /
Résultat : 2
```

### Indices
- Attention à la division par zéro
- Utilisez un `switch` ou des `if/else` pour choisir l'opération

### Fichier à créer
`ex1_2_calculatrice.cpp`

---

## Exercice 1.3 : Tableau dynamique simple (Moyen)
**Objectifs :** Allocation dynamique, tableaux, boucles

### Énoncé
Créez un programme qui :
1. Demande à l'utilisateur combien de nombres il veut entrer
2. Alloue dynamiquement un tableau de cette taille
3. Remplit le tableau avec les nombres entrés par l'utilisateur
4. Affiche la somme et la moyenne
5. Libère la mémoire

**Exemple d'exécution :**
```
Combien de nombres ? 4
Nombre 1 : 10
Nombre 2 : 20
Nombre 3 : 15
Nombre 4 : 25
Somme : 70
Moyenne : 17.5
```

### Indices
- `int *tab = new int[size];`
- N'oubliez pas `delete[] tab;`

### Fichier à créer
`ex1_3_tableau_dynamique.cpp`

---

## Exercice 1.4 : Triangle de nombres (Moyen)
**Objectifs :** Tableaux 2D dynamiques

### Énoncé
Créez un programme qui génère et affiche un triangle de nombres :
```
1
2 3
4 5 6
7 8 9 10
```

Le nombre de lignes est demandé à l'utilisateur.
Utilisez un tableau 2D dynamique où chaque ligne a une taille différente.

### Indices
```cpp
int **triangle = new int*[lines];
for (int i = 0; i < lines; i++) {
    triangle[i] = new int[i + 1];  // Ligne i a (i+1) éléments
}
```

### Fichier à créer
`ex1_4_triangle.cpp`

---

## Exercice 1.5 : Manipulations de strings (Moyen)
**Objectifs :** Classe string, fonctions surchargées

### Énoncé
Créez plusieurs versions d'une fonction `format()` :
1. `format(string text)` : met en majuscules (simulation simple)
2. `format(string text, char separator)` : remplace les espaces par le séparateur
3. `format(string text, int maxLength)` : tronque à maxLength caractères

Testez toutes les versions.

### Exemple
```cpp
format("hello world");           // "HELLO WORLD"
format("hello world", '_');      // "hello_world"
format("hello world", 5);        // "hello"
```

### Indices
- Surcharge de fonctions
- Pour la majuscule : `text[i] = toupper(text[i]);`

### Fichier à créer
`ex1_5_format.cpp`

---

## Exercice 1.6 : Passage par référence (Moyen)
**Objectifs :** Références, passage d'arguments

### Énoncé
Créez une fonction `swap()` qui échange deux valeurs :
1. Version par pointeur : `void swapPtr(int *a, int *b)`
2. Version par référence : `void swapRef(int &a, int &b)`

Créez aussi une fonction `stats()` qui calcule min, max et moyenne d'un tableau :
```cpp
void stats(int *tab, int size, int &min, int &max, double &avg)
```

### Exemple
```cpp
int x = 5, y = 10;
swapRef(x, y);  // x=10, y=5

int tab[] = {3, 7, 1, 9, 2};
int min, max;
double avg;
stats(tab, 5, min, max, avg);  // min=1, max=9, avg=4.4
```

### Fichier à créer
`ex1_6_references.cpp`

---

# NIVEAU 2 : Classes simples (Chapitre 2)

## Exercice 2.1 : Classe Point (Facile)
**Objectifs :** Déclaration de classe, constructeurs, méthodes

### Énoncé
Créez une classe `Point` représentant un point 2D :

**Attributs privés :**
- `x` (double)
- `y` (double)

**Méthodes publiques :**
- Constructeur par défaut : `Point()` → (0, 0)
- Constructeur avec paramètres : `Point(double x, double y)`
- `display()` : affiche "(x, y)"
- `distanceFrom(Point other)` : calcule la distance avec un autre point
- Getters et setters

**Formule de distance :**
```
d = sqrt((x2-x1)² + (y2-y1)²)
```

### Fichiers à créer
- `Point.hpp`
- `Point.cpp`
- `ex2_1_main.cpp` (test)

---

## Exercice 2.2 : Classe Rectangle (Moyen)
**Objectifs :** Constructeurs multiples, méthodes const

### Énoncé
Créez une classe `Rectangle` :

**Attributs privés :**
- `width` (int)
- `height` (int)

**Constructeurs :**
- Par défaut : 0x0
- Un paramètre : carré (width = height = side)
- Deux paramètres : rectangle quelconque

**Méthodes publiques :**
- `area() const` : retourne la surface
- `perimeter() const` : retourne le périmètre
- `isSquare() const` : vérifie si c'est un carré
- `display() const` : affiche les dimensions

### Test
```cpp
Rectangle r1;              // 0x0
Rectangle r2(5);           // 5x5 (carré)
Rectangle r3(3, 7);        // 3x7

cout << r2.area();         // 25
cout << r2.isSquare();     // true
cout << r3.isSquare();     // false
```

### Fichiers à créer
- `Rectangle.hpp`
- `Rectangle.cpp`
- `ex2_2_main.cpp`

---

## Exercice 2.3 : Classe BankAccount avec compteur (Moyen)
**Objectifs :** Attributs/méthodes static, this

### Énoncé
Créez une classe `BankAccount` :

**Attributs privés :**
- `accountNumber` (int) : numéro unique
- `owner` (string)
- `balance` (double)
- `static accountsCounter` (int) : compte total de comptes créés

**Méthodes publiques :**
- Constructeur avec owner et balance initial
- `deposit(double amount)`
- `withdraw(double amount)` : retourne true si succès, false sinon
- `transfer(BankAccount &other, double amount)` : transfère vers autre compte
- `display() const`
- `static getAccountsCounter()` : retourne le nombre de comptes

**Règles :**
- Pas de retrait si solde insuffisant
- accountNumber est auto-incrémenté (1, 2, 3, ...)

### Test
```cpp
BankAccount acc1("Alice", 1000);
BankAccount acc2("Bob", 500);

acc1.transfer(acc2, 200);
acc1.display();  // Alice, #1, 800
acc2.display();  // Bob, #2, 700

cout << BankAccount::getAccountsCounter();  // 2
```

### Fichiers à créer
- `BankAccount.hpp`
- `BankAccount.cpp`
- `ex2_3_main.cpp`

---

## Exercice 2.4 : Classe Student avec destructeur (Moyen)
**Objectifs :** Destructeur, gestion de ressources

### Énoncé
Créez une classe `Student` :

**Attributs privés :**
- `name` (string)
- `grades` (int*) : tableau dynamique de notes
- `nbGrades` (int)

**Méthodes publiques :**
- Constructeur : `Student(string name, int nbGrades)`
- Destructeur
- `setGrade(int index, int grade)`
- `getGrade(int index) const`
- `average() const`
- `display() const`

**Important :** Le destructeur doit libérer le tableau de notes.

### Test
```cpp
Student s("Alice", 5);
s.setGrade(0, 15);
s.setGrade(1, 18);
s.setGrade(2, 12);
s.setGrade(3, 16);
s.setGrade(4, 14);

s.display();     // Alice: [15, 18, 12, 16, 14]
cout << s.average();  // 15
```

### Fichiers à créer
- `Student.hpp`
- `Student.cpp`
- `ex2_4_main.cpp`

---

## Exercice 2.5 : Classe Matrix (Difficile)
**Objectifs :** Tableaux 2D dynamiques, const, this

### Énoncé
Créez une classe `Matrix` pour des matrices d'entiers :

**Attributs privés :**
- `data` (int**)
- `rows` (int)
- `cols` (int)

**Méthodes publiques :**
- Constructeur : `Matrix(int rows, int cols)`
- Destructeur
- `set(int i, int j, int value)`
- `get(int i, int j) const`
- `fill(int value)` : remplit toute la matrice
- `display() const`
- `add(const Matrix &other)` : additionne deux matrices (retourne nouvelle matrice)

### Test
```cpp
Matrix m1(2, 3);
m1.fill(5);
m1.set(0, 0, 1);
m1.set(1, 2, 9);
m1.display();
// [1, 5, 5]
// [5, 5, 9]

Matrix m2(2, 3);
m2.fill(2);

Matrix m3 = m1.add(m2);  // Attention : problème de copie !
m3.display();
```

**Note :** Cet exercice révèle un problème (on verra la solution au niveau 3).

### Fichiers à créer
- `Matrix.hpp`
- `Matrix.cpp`
- `ex2_5_main.cpp`

---

## Exercice 2.6 : Classe Date avec validation (Moyen)
**Objectifs :** Validation, getters/setters, méthodes const

### Énoncé
Créez une classe `Date` :

**Attributs privés :**
- `day`, `month`, `year` (int)

**Méthodes publiques :**
- Constructeur avec validation
- Getters/setters avec validation
- `isValid() const` : vérifie si la date est valide
- `isLeapYear() const` : vérifie si l'année est bissextile
- `display() const` : format JJ/MM/AAAA
- `compare(const Date &other) const` : retourne -1, 0, ou 1

**Règles de validation :**
- Mois : 1-12
- Jours : selon le mois (28/29 pour février, 30 ou 31 pour les autres)
- Année bissextile : divisible par 4 sauf si divisible par 100, sauf si divisible par 400

### Test
```cpp
Date d1(29, 2, 2024);  // OK (2024 est bissextile)
Date d2(29, 2, 2023);  // Devrait afficher une erreur ou ajuster

d1.display();  // 29/02/2024
cout << d1.isLeapYear();  // true
```

### Fichiers à créer
- `Date.hpp`
- `Date.cpp`
- `ex2_6_main.cpp`

---

# NIVEAU 3 : Gestion mémoire (Chapitre 3)

## Exercice 3.1 : Classe Array en OCCF (Moyen)
**Objectifs :** OCCF complet

### Énoncé
Créez une classe `Array` pour gérer un tableau dynamique d'entiers.
La classe DOIT être en **Orthodox Canonical Class Form**.

**Attributs privés :**
- `data` (int*)
- `size` (int)

**Méthodes publiques (OCCF) :**
- Constructeur par défaut
- Constructeur avec taille
- Constructeur de copie
- Opérateur d'affectation
- Destructeur

**Autres méthodes :**
- `set(int index, int value)`
- `get(int index) const`
- `getSize() const`
- `display() const`

### Test
```cpp
Array a1(5);
a1.set(0, 10);
a1.set(1, 20);
a1.display();  // [10, 20, 0, 0, 0]

Array a2 = a1;       // Constructeur de copie
a2.set(0, 99);
a1.display();        // [10, 20, 0, 0, 0] (pas modifié)
a2.display();        // [99, 20, 0, 0, 0]

Array a3(3);
a3 = a1;             // Opérateur d'affectation
a3.display();        // [10, 20, 0, 0, 0]
```

### Fichiers à créer
- `Array.hpp`
- `Array.cpp`
- `ex3_1_main.cpp`

---

## Exercice 3.2 : Classe String personnalisée (Difficile)
**Objectifs :** OCCF, manipulation de chaînes C

### Énoncé
Créez votre propre classe `MyString` (n'utilisez pas std::string) :

**Attributs privés :**
- `str` (char*)
- `length` (int)

**Méthodes OCCF :**
- Constructeur par défaut : chaîne vide
- Constructeur : `MyString(const char* s)`
- Constructeur de copie
- Opérateur d'affectation
- Destructeur

**Autres méthodes :**
- `getLength() const`
- `getCString() const` : retourne le char*
- `append(const MyString &other)` : concatène
- `display() const`

### Test
```cpp
MyString s1("Hello");
MyString s2(" World");

s1.append(s2);
s1.display();  // "Hello World"

MyString s3 = s1;  // Copie profonde
```

### Indices
- `strlen()`, `strcpy()`, `strcat()` de `<cstring>`
- Toujours terminer par '\0'

### Fichiers à créer
- `MyString.hpp`
- `MyString.cpp`
- `ex3_2_main.cpp`

---

## Exercice 3.3 : Classe Vector dynamique (Difficile)
**Objectifs :** OCCF, réallocation dynamique

### Énoncé
Créez une classe `Vector` (comme std::vector simplifié) :

**Attributs privés :**
- `data` (int*)
- `size` (int) : nombre d'éléments
- `capacity` (int) : taille allouée

**Méthodes OCCF complètes**

**Autres méthodes :**
- `push_back(int value)` : ajoute en fin (réalloue si nécessaire)
- `pop_back()` : retire le dernier élément
- `at(int index) const`
- `getSize() const`
- `getCapacity() const`
- `display() const`

**Stratégie :** Quand size == capacity, doubler la capacity.

### Test
```cpp
Vector v;
v.push_back(10);
v.push_back(20);
v.push_back(30);
v.display();  // [10, 20, 30]

Vector v2 = v;  // Deep copy
v2.pop_back();
v2.display();   // [10, 20]
v.display();    // [10, 20, 30] (inchangé)
```

### Fichiers à créer
- `Vector.hpp`
- `Vector.cpp`
- `ex3_3_main.cpp`

---

## Exercice 3.4 : Composition - Classe Computer (Moyen)
**Objectifs :** Composition

### Énoncé
Créez deux classes en relation de composition :

**Classe CPU :**
- `brand` (string)
- `cores` (int)
- Constructeur, display()

**Classe Computer :**
- `model` (string)
- `cpu` (CPU) : **composition** (objet membre)
- `ram` (int)

Le Computer crée et possède son CPU.

### Test
```cpp
Computer pc("Dell XPS", "Intel", 8, 16);
pc.display();
// Dell XPS
// CPU: Intel, 8 cores
// RAM: 16 GB
```

### Fichiers à créer
- `CPU.hpp` / `CPU.cpp`
- `Computer.hpp` / `Computer.cpp`
- `ex3_4_main.cpp`

---

## Exercice 3.5 : Agrégation - Classe Library (Moyen)
**Objectifs :** Agrégation

### Énoncé
Créez deux classes en relation d'agrégation :

**Classe Book :**
- `title` (string)
- `author` (string)
- Constructeur, display()

**Classe Library :**
- `name` (string)
- `books` (Book**) : **agrégation** (tableau de pointeurs)
- `nbBooks` (int)
- `maxBooks` (int)

La Library référence des Books qui existent indépendamment.

**Méthodes :**
- `addBook(Book *book)`
- `removeBook(int index)` : retire la référence (ne détruit PAS le book)
- `displayBooks() const`

### Test
```cpp
Book b1("1984", "Orwell");
Book b2("Dune", "Herbert");

Library lib("City Library", 10);
lib.addBook(&b1);
lib.addBook(&b2);
lib.displayBooks();

// b1 et b2 existent indépendamment de lib
```

### Fichiers à créer
- `Book.hpp` / `Book.cpp`
- `Library.hpp` / `Library.cpp`
- `ex3_5_main.cpp`

---

## Exercice 3.6 : Classe ContactList (Difficile)
**Objectifs :** OCCF + Composition

### Énoncé
Créez un système de gestion de contacts :

**Classe Contact :**
- `name` (string)
- `phone` (string)
- Constructeur, display()

**Classe ContactList :**
- `contacts` (Contact*) : tableau dynamique
- `size` (int)
- `capacity` (int)

**OCCF complet pour ContactList !**

**Autres méthodes :**
- `addContact(const Contact &c)`
- `removeContact(int index)`
- `findByName(string name) const` : retourne l'index (-1 si non trouvé)
- `display() const`

### Test
```cpp
ContactList list1;
list1.addContact(Contact("Alice", "0601020304"));
list1.addContact(Contact("Bob", "0605060708"));

ContactList list2 = list1;  // Deep copy
list2.addContact(Contact("Charlie", "0609101112"));

list1.display();  // 2 contacts
list2.display();  // 3 contacts
```

### Fichiers à créer
- `Contact.hpp` / `Contact.cpp`
- `ContactList.hpp` / `ContactList.cpp`
- `ex3_6_main.cpp`

---

# NIVEAU 4 : Projets intégrés

## Projet 4.1 : Système de gestion d'étudiants (Complexe)
**Objectifs :** Intégration complète des concepts

### Énoncé
Créez un système complet de gestion d'étudiants avec plusieurs classes :

**Classe Grade :**
- `subject` (string)
- `value` (double)

**Classe Student :**
- `id` (int) - static counter
- `name` (string)
- `grades` (Grade*) - tableau dynamique
- `nbGrades` (int)
- OCCF complet
- Méthodes : addGrade, average, display

**Classe Classroom :**
- `name` (string)
- `students` (Student**) - agrégation
- `nbStudents`, `maxStudents` (int)
- Méthodes : addStudent, removeStudent, classAverage, displayAll

**Fonctionnalités du programme :**
1. Menu interactif
2. Ajouter des étudiants
3. Ajouter des notes à un étudiant
4. Afficher tous les étudiants
5. Calculer la moyenne de la classe
6. Sauvegarder/Charger depuis un fichier (bonus)

### Fichiers à créer
- `Grade.hpp` / `Grade.cpp`
- `Student.hpp` / `Student.cpp`
- `Classroom.hpp` / `Classroom.cpp`
- `main.cpp`

---

## Projet 4.2 : Jeu de cartes (Complexe)
**Objectifs :** Composition, agrégation, tableaux d'objets

### Énoncé
Créez un jeu de cartes complet :

**Classe Card :**
- `suit` (string) : "Hearts", "Diamonds", "Clubs", "Spades"
- `rank` (string) : "2" à "10", "J", "Q", "K", "A"
- `value` (int) : valeur numérique
- Méthodes : display

**Classe Deck :**
- `cards` (Card*) : 52 cartes
- OCCF complet
- Méthodes :
  - `shuffle()` : mélange aléatoirement
  - `draw()` : tire une carte
  - `reset()` : remet toutes les cartes

**Classe Player :**
- `name` (string)
- `hand` (Card*) : cartes en main
- `nbCards` (int)
- Méthodes : addCard, playCard, showHand

**Classe Game :**
- `deck` (Deck) : composition
- `players` (Player**) : agrégation
- Méthodes : dealCards, playRound

### Jeu suggéré
Bataille simple : chaque joueur tire une carte, la plus haute gagne.

### Fichiers à créer
- `Card.hpp` / `Card.cpp`
- `Deck.hpp` / `Deck.cpp`
- `Player.hpp` / `Player.cpp`
- `Game.hpp` / `Game.cpp`
- `main.cpp`

---

## Projet 4.3 : Mini système bancaire (Très complexe)
**Objectifs :** Architecture complète

### Énoncé
Système bancaire avec plusieurs types de comptes :

**Classe abstraite Account :**
- `accountNumber` (static counter)
- `owner` (string)
- `balance` (double)
- OCCF complet
- Méthodes virtuelles : deposit, withdraw, display

**Classe SavingsAccount :** (hérite de Account)
- `interestRate` (double)
- Méthode : applyInterest()

**Classe CheckingAccount :** (hérite de Account)
- `overdraftLimit` (double)
- withdraw avec découvert autorisé

**Classe Transaction :**
- `type` (string) : "deposit", "withdraw", "transfer"
- `amount` (double)
- `date` (string)

**Classe Bank :**
- `name` (string)
- `accounts` (Account**) : agrégation
- `transactions` (Transaction*) : composition
- Méthodes :
  - createAccount
  - transfer
  - showAllAccounts
  - showTransactions

**Programme :**
Menu interactif complet avec toutes les fonctionnalités bancaires.

**Note :** Cet exercice utilise l'héritage (pas encore vu), adaptez selon votre niveau.

### Fichiers à créer
- `Account.hpp` / `Account.cpp`
- `SavingsAccount.hpp` / `SavingsAccount.cpp`
- `CheckingAccount.hpp` / `CheckingAccount.cpp`
- `Transaction.hpp` / `Transaction.cpp`
- `Bank.hpp` / `Bank.cpp`
- `main.cpp`

---

# CONSEILS POUR RÉUSSIR LES EXERCICES

## Organisation
1. **Créez un dossier par exercice** : ex1_1/, ex1_2/, etc.
2. **Testez au fur et à mesure** : compilez après chaque fonction
3. **Utilisez git** pour versionner votre code

## Compilation
```bash
# Exercice simple (un seul fichier)
g++ -o prog ex1_1_hello_user.cpp

# Avec plusieurs fichiers
g++ -o prog Point.cpp ex2_1_main.cpp

# Avec tous les .cpp du dossier
g++ -o prog *.cpp
```

## Débogage
1. Utilisez `cout` pour afficher l'état des variables
2. Vérifiez les fuites mémoire avec valgrind (Linux/Mac) :
   ```bash
   valgrind --leak-check=full ./prog
   ```
3. Testez les cas limites (0, négatifs, etc.)

## Code::Blocks
- **Nouveau projet** : File → New → Project → Console Application
- **Ajouter des fichiers** : Right-click sur projet → Add files
- **Build** : F9
- **Run** : Ctrl+F10

## Checklist avant de considérer un exercice terminé
- [ ] Le code compile sans erreur ni warning
- [ ] Tous les cas d'usage sont testés
- [ ] Pas de fuite mémoire (tous les new ont leur delete)
- [ ] Le code est commenté
- [ ] Les noms de variables/fonctions sont clairs
- [ ] L'indentation est correcte

---

# BARÈME D'AUTO-ÉVALUATION

## Niveau 1 (Chapitre 1)
- 6 exercices × 5 points = **30 points**
- Objectif minimal : 20/30 (4 exercices réussis)

## Niveau 2 (Chapitre 2)
- 6 exercices × 10 points = **60 points**
- Objectif minimal : 40/60 (4 exercices réussis)

## Niveau 3 (Chapitre 3)
- 6 exercices × 15 points = **90 points**
- Objectif minimal : 60/90 (4 exercices réussis)

## Niveau 4 (Projets)
- 3 projets × 40 points = **120 points**
- Objectif minimal : 80/120 (2 projets réussis)

## Total
**300 points** maximum

**Niveaux de maîtrise :**
- 250-300 : Expert
- 200-249 : Avancé
- 150-199 : Intermédiaire
- 100-149 : Débutant
- < 100 : Révision nécessaire

---

# SOLUTIONS

Les solutions seront fournies dans un fichier séparé : `solutions_cpp.md`

**Conseil :** Essayez VRAIMENT de faire les exercices avant de regarder les solutions !

---

**Bon courage ! 💪**