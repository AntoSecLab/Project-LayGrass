# Résumé Complet - Chapitre 7 : Compléments C++

## Table des matières
1. [Templates](#1-templates)
2. [Introduction à la STL](#2-introduction-à-la-stl)
3. [Smart Pointers](#3-smart-pointers)
4. [Checklist de révision](#checklist-de-révision)

---

# 1. TEMPLATES

## Principe

**Concept :** Technique de **factorisation de code** différente de l'héritage

**Objectif :** Configurer des fonctions/classes pour qu'elles fonctionnent avec **n'importe quel type**

**Avantage :** Écrire une seule fois le code au lieu de le dupliquer pour chaque type

```cpp
// Sans template : il faut surcharger pour chaque type
int maximum(int x, int y) {
    if (x > y) return x;
    else return y;
}

double maximum(double x, double y) {
    if (x > y) return x;
    else return y;
}

// Avec template : UNE SEULE fonction pour tous les types !
template <typename T>
T maximum(T x, T y) {
    if (x > y) return x;
    else return y;
}
```

---

## Templates de fonctions

### Syntaxe de base

```cpp
template <typename T>
T maximum(T x, T y) {
    if (x > y) {
        return x;
    } else {
        return y;
    }
}
```

**Utilisation :**
```cpp
int main() {
    int a = 3, b = 5;
    double c = 1.2, d = 1.1;

    cout << maximum(a, b) << endl;    // 5 (instancie int maximum(int, int))
    cout << maximum(c, d) << endl;    // 1.2 (instancie double maximum(double, double))

    return 0;
}
```

### Déclaration de template

```cpp
template <typename R, typename S, ..., class T, class U, ...>
```

- **`typename`** : pour déclarer un type générique
- **`class`** : équivalent à typename (même usage)
- Plusieurs paramètres possibles

**Règle importante :** Chaque paramètre de template doit être utilisé **au moins une fois** dans les paramètres de la fonction

### Exemple avec classe comme paramètre

```cpp
template <class T>
T maximum(T x, T y) {
    if (x > y) {   // La classe T DOIT avoir l'opérateur > surchargé !
        return x;
    } else {
        return y;
    }
}
```

### Placement du code

⚠️ **IMPORTANT** : Contrairement aux fonctions classiques :
- **IMPOSSIBLE** de séparer déclaration (.hpp) et implémentation (.cpp)
- **Déclaration ET implémentation dans le MÊME fichier** (généralement .hpp)

Raison : Le compilateur doit voir tout le code pour instancier la fonction selon les types utilisés

### Coexistence template/fonction classique

Si une version template ET une version classique existent, c'est la version **classique** qui sera choisie si les types correspondent.

```cpp
int maximum(int x, int y);           // Version classique

template <typename T>
T maximum(T x, T y);                  // Version template

int a = 5, b = 3;
maximum(a, b);  // Appelle la version classique int maximum(int, int)
```

---

## Templates de classes

### Syntaxe de base

```cpp
template <typename T>
class Array {
private:
    T* tab;
    int nb;

public:
    Array(int n = 1);
    ~Array();
    T& operator[](int i);
};
```

**Déclaration :** Même syntaxe que les fonctions
```cpp
template <typename R, typename S, ..., class T, class U, ...>
```

### Implémentation des méthodes

#### Style 1 : Méthodes DANS la classe
```cpp
template <class T>
class Array {
private:
    T* tab;
    int nb;

public:
    Array(int n = 1) {
        nb = n;
        tab = new T[nb];
    }

    ~Array() { delete[] tab; }

    T& operator[](int i) { return tab[i]; }
};
```

#### Style 2 : Méthodes HORS de la classe
```cpp
// Déclaration
template <class T>
class Array {
private:
    T* tab;
    int nb;

public:
    Array(int n = 1);
    ~Array();
    T& operator[](int i);
};

// Implémentation (DANS LE MÊME FICHIER !)
template <class T>
Array<T>::Array(int n) {
    nb = n;
    tab = new T[nb];
}

template <class T>
Array<T>::~Array() {
    delete[] tab;
}

template <class T>
T& Array<T>::operator[](int i) {
    return tab[i];
}
```

**Syntaxe importante :**
- Chaque méthode doit être précédée de `template <class T>`
- Le nom de la classe devient `Array<T>` (pas juste `Array`)

### Utilisation

```cpp
int main() {
    Array<int> a(10);        // Tableau de 10 entiers
    Array<double> b(10);     // Tableau de 10 doubles

    int i;
    for (i = 0; i < 10; i++) {
        a[i] = (i+1) * (i+1);
        b[i] = (i+1.1) * (i+1);
    }

    for (i = 0; i < 10; i++) {
        cout << a[i] << " " << b[i] << endl;
    }

    return 0;
}
```

### Valeurs par défaut

On peut donner des valeurs par défaut aux paramètres de template :

```cpp
template <class T = int>
class Array {
    // ...
};

int main() {
    Array<> a(10);     // Équivaut à Array<int> a(10);

    for (int i = 0; i < 10; i++) {
        a[i] = (i+1) * (i+1);
    }

    return 0;
}
```

### Paramètres variables

Une classe peut être paramétrée par une **variable** (pas seulement un type) :

```cpp
template <class T, int nb = 1>
class Array {
private:
    T* tab;
    // nb n'est PLUS un attribut, c'est un paramètre de template !

public:
    Array();
    ~Array();
    T& operator[](int i);
};

template <class T, int nb>
Array<T, nb>::Array() {
    tab = new T[nb];  // nb est connu à la compilation
}

template <class T, int nb>
Array<T, nb>::~Array() {
    delete[] tab;
}

template <class T, int nb>
T& Array<T, nb>::operator[](int i) {
    return tab[i];
}
```

**Utilisation :**
```cpp
int main() {
    Array<int, 12> a;  // Tableau de 12 entiers

    for (int i = 0; i < 12; i++) {
        a[i] = (i+1) * (i+1);
    }

    for (int i = 0; i < 12; i++) {
        cout << a[i] << " ";
    }

    return 0;
}
```

### Méthodes template dans une classe

Une classe (template ou non) peut contenir des **méthodes template** :

```cpp
class MyClass {
public:
    template <typename T>
    void display(T value) {
        cout << value << endl;
    }
};
```

⚠️ **ATTENTION :** Les méthodes virtuelles **NE PEUVENT PAS** être des templates !

---

# 2. INTRODUCTION À LA STL

## Vue d'ensemble

**STL** = Standard Template Library

**Objectif :** Ensemble de classes template prêtes à l'emploi pour éviter de réinventer la roue

**Trois catégories principales :**
1. **Containers** : structures de données pour stocker des données
2. **Iterators** : pointeurs généralisés pour parcourir les containers
3. **Algorithms** : fonctions pour traiter les données (tri, recherche, etc.)

**Include nécessaire selon le container :**
```cpp
#include <vector>
#include <deque>
#include <stack>
#include <queue>
#include <map>
#include <set>
#include <algorithm>  // Pour les algorithmes
```

---

## Containers

### Deux familles

#### 1. Containers séquentiels (Sequence containers)
Éléments stockés de manière **linéaire**, accessibles par **index** ou **ordre d'insertion**

- **vector** : tableau dynamique
- **deque** : double-ended queue (ajout/suppression aux deux bouts)
- **list** : liste chaînée
- **stack** : pile (LIFO)
- **queue** : file (FIFO)

#### 2. Containers associatifs (Associative containers)
Éléments accessibles par **clé**, optimisés pour la **recherche**

- **set** : ensemble (clés uniques)
- **multiset** : ensemble avec doublons
- **map** : dictionnaire (paires clé/valeur)
- **multimap** : dictionnaire avec clés multiples

---

## Container : vector

### Caractéristiques

- **Tableau dynamique** dont la taille peut changer
- Ajout/suppression **à la fin**
- Accès par index `[]`

### Déclaration

```cpp
#include <vector>
using namespace std;

vector<T> a;              // Vecteur vide de type T
vector<T> a(n);           // Vecteur de n éléments (initialisés à 0 si T numérique)
vector<T> a(n, val);      // Vecteur de n éléments initialisés à val
```

**Exemples :**
```cpp
vector<int> a;            // Vecteur vide
vector<int> b(10);        // 10 entiers initialisés à 0
vector<int> c(5, 2);      // 5 entiers initialisés à 2
```

### Accès aux éléments

```cpp
vector<int> a(3, 10);
a[1] = 23;
cout << a[0] << " " << a[1] << " " << a[2];  // Affiche: 10 23 10
```

### Ajout/Suppression à la fin

```cpp
vector<int> a;

a.push_back(5);    // Ajoute 5 à la fin
a.push_back(7);    // Ajoute 7 à la fin
a.push_back(3);    // Ajoute 3 à la fin
// a contient maintenant: [5, 7, 3]

cout << a[0] << " " << a[1] << " " << a[2];  // 5 7 3

a.pop_back();      // Supprime le dernier élément (3)
// a contient maintenant: [5, 7]
```

### Accès au premier/dernier élément

```cpp
vector<int> a(3, 2);

a.front() = 1;     // Modifie le premier élément
a.back() = 3;      // Modifie le dernier élément

cout << a.front() << " " << a[1] << " " << a.back();  // 1 2 3
```

---

## Méthodes communes à TOUS les containers

### Constructeurs

```cpp
vector<int> a(3, 2);       // Constructeur paramétré
vector<int> b(a);          // Constructeur de copie
vector<int> c;
c = a;                     // Opérateur d'affectation
```

### Méthodes communes

```cpp
// Taille
int taille = a.size();     // Retourne le nombre d'éléments

// Vérifier si vide
bool vide = a.empty();     // true si vide, false sinon

// Vider le container
a.clear();                 // Détruit tout le contenu, taille = 0

// Échanger deux containers
vector<int> a(3, 2);
vector<int> b(2, 6);
a.swap(b);                 // a et b échangent leur contenu
```

**Exemple :**
```cpp
vector<int> a(3, 2);
vector<int> b(2, 6);

cout << "a size: " << a.size() << endl;    // 3
a.clear();
cout << "a size: " << a.size() << endl;    // 0
a.swap(b);
cout << "a size: " << a.size() << endl;    // 2
cout << "b size: " << b.size() << endl;    // 0
cout << "But b update... " << b[1] << endl; // ERREUR : b est vide !
```

---

## Container : deque

**Double-Ended QUEue** = Queue à deux bouts

**Différence avec vector :** On peut ajouter/supprimer **au début ET à la fin**

### Méthodes supplémentaires

```cpp
#include <deque>

deque<int> a(2, 1);

a.push_front(0);    // Ajoute 0 au début
a.push_back(2);     // Ajoute 2 à la fin
// a contient: [0, 1, 1, 2]

cout << a.size();   // 4
cout << a[0] << a[1] << a[2] << a[3];  // 0 1 1 2
```

**IMPORTANT :** Quand on ajoute/supprime au début, les indices sont **décalés** !

---

## Container : stack

**Pile LIFO** (Last In, First Out) = Dernier entré, premier sorti

### Méthodes

```cpp
#include <stack>

stack<int> a;

a.push(1);       // Empile 1
a.push(2);       // Empile 2
a.push(3);       // Empile 3
// Pile: [3 (top), 2, 1]

cout << a.top();  // 3 (consulte le sommet sans dépiler)
a.pop();          // Dépile (enlève 3, ne retourne RIEN)
cout << a.top();  // 2
```

**IMPORTANT :**
- `top()` : **consulte** le sommet (ne modifie pas)
- `pop()` : **supprime** le sommet (ne retourne RIEN)

---

## Container : queue

**File FIFO** (First In, First Out) = Premier entré, premier sorti

### Méthodes

```cpp
#include <queue>

queue<int> a;

a.push(1);        // Enfile 1
a.push(2);        // Enfile 2
a.push(3);        // Enfile 3
// File: [1, 2, 3] (1 au début, 3 à la fin)

cout << a.front();  // 1 (consulte le premier)
a.pop();            // Défile (enlève 1, ne retourne RIEN)
cout << a.front();  // 2
```

---

## Container : priority_queue

**File avec priorité** : seul le **plus grand** élément est accessible

### Caractéristiques

- Éléments **triés automatiquement**
- Accès uniquement au **maximum**
- Nécessite l'opérateur `<` pour les types personnalisés

### Méthodes

```cpp
#include <queue>

priority_queue<int> a;

a.push(2);
a.push(3);
a.push(1);
// a contient: 3, 2, 1 (triés automatiquement)

cout << a.top();  // 3 (le plus grand)
a.pop();          // Supprime 3
cout << a.top();  // 2
```

---

## Container : map

**Dictionnaire** : paires clé/valeur

**Différence avec vector :** Les indices peuvent être de **n'importe quel type** (pas seulement int)

### Déclaration et utilisation

```cpp
#include <map>

map<string, int> a;  // Map avec clés = string, valeurs = int

a["Marina"] = 123;
a["Sixtine"] = 456;

cout << a["Marina"] << " " << a["Sixtine"];  // 123 456
```

### Suppression

```cpp
map<string, int> a;
a["Marina"] = 123;
a["Sixtine"] = 456;

a.erase("Sixtine");    // Supprime la paire avec la clé "Sixtine"

cout << "a size: " << a.size();  // 1
```

**IMPORTANT :** Les éléments d'une map sont **triés par clé** (ordre alphabétique pour les strings)

---

## Autres containers associatifs

### set
Comme map, mais clé = valeur (ensemble d'éléments uniques)

### multimap et multiset
Comme map et set, mais **autorisent les doublons de clés**

---

## Iterators (Itérateurs)

### Concept

**Pointeurs généralisés** adaptés aux containers

**Similitudes avec les pointeurs :**
- Opérateur `*` pour accéder à l'élément
- Arithmétique : `++`, `--` pour se déplacer

### Déclaration

```cpp
vector<int>::iterator i;        // Itérateur sur vector<int>
map<string, int>::iterator i;   // Itérateur sur map<string, int>
```

**Syntaxe générale :**
```cpp
ContainerType<T>::iterator nom;
```

### Méthodes clés

```cpp
vector<int> a;

a.begin();    // Retourne un itérateur sur le PREMIER élément
a.end();      // Retourne un itérateur APRÈS le dernier élément
```

### Parcours d'un vector

```cpp
vector<int> a(4, 1);
vector<int>::iterator i;

for (i = a.begin(); i < a.end(); i++) {
    cout << *i << " ";  // Affiche: 1 1 1 1
}
```

### Parcours d'une map

Pour une map, l'itérateur pointe vers une **paire** :
- `i->first` : la clé
- `i->second` : la valeur

```cpp
map<string, int> a;
map<string, int>::iterator i;

a["Marina"] = 123;
a["Sixtine"] = 456;
a["Mathilde"] = 789;

for (i = a.begin(); i != a.end(); i++) {
    cout << i->first << " " << i->second << endl;
}
// Affiche (ordre alphabétique):
// Marina 123
// Mathilde 789
// Sixtine 456
```

### Insertion avec itérateurs

#### insert(i, val)
Insère `val` à la position `i`, décale les suivants

```cpp
vector<int> a;
vector<int>::iterator i, j;

a.push_back(1);
a.push_back(3);
a.push_back(4);

i = a.begin();
i++;
j = a.insert(i, 2);  // Insère 2 à la position 1

cout << a[0] << a[1] << a[2] << a[3];  // 1 2 3 4
cout << *j;  // 2 (retourne un itérateur sur l'élément inséré)
```

#### insert(i, n, val)
Insère `n` fois `val` à la position `i`

```cpp
vector<int> a;

a.push_back(1);
a.push_back(3);
a.push_back(4);

i = a.begin();
i++;
a.insert(i, 2, 7);  // Insère 2 fois 7 à la position 1

cout << a[0] << a[1] << a[2] << a[3] << a[4];  // 1 7 7 3 4
```

#### insert(i, j, k)
Insère les éléments entre `j` et `k` (exclus) à la position `i`

```cpp
vector<int> a;
deque<int> b(3, 2);

a.push_back(1);
a.push_back(3);
a.push_back(4);

i = a.begin();
i++;
j = b.begin();
j++;
k = b.end();

a.insert(i, j, k);  // Insère éléments de b[1] à b[2] dans a

cout << a[0] << a[1] << a[2] << a[3] << a[4];  // 1 2 2 3 4
```

### Suppression avec itérateurs

#### erase(i)
Supprime l'élément à la position `i`

```cpp
vector<int> a;

a.push_back(1);
a.push_back(2);
a.push_back(3);
a.push_back(4);

i = a.begin();
i++;
j = a.end();
j--;

a.erase(i, j);  // Supprime de a[1] à a[2] (j exclus)

cout << "a size: " << a.size();     // 2
cout << a[0] << a[1];               // 1 4
```

---

## Algorithms

**Include nécessaire :**
```cpp
#include <algorithm>
```

### find(i, j, val)
Cherche `val` entre les itérateurs `i` et `j` (exclus)

**Retour :**
- Itérateur sur l'élément trouvé
- `j` si non trouvé

```cpp
vector<int> a;
vector<int>::iterator i;

a.push_back(3);
a.push_back(9);
a.push_back(1);
a.push_back(5);

i = find(a.begin(), a.end(), 9);
cout << *i;  // 9
```

### count(i, j, val)
Compte le nombre d'occurrences de `val` entre `i` et `j` (exclus)

```cpp
vector<int> a;

a.push_back(3);
a.push_back(1);
a.push_back(1);
a.push_back(5);
a.push_back(1);

cout << count(a.begin(), a.end(), 1);  // 3
```

### sort(i, j)
Trie les éléments entre `i` et `j` (exclus) par **ordre croissant**

```cpp
vector<int> a;

a.push_back(3);
a.push_back(9);
a.push_back(1);
a.push_back(5);

sort(a.begin(), a.end());

cout << a[0] << a[1] << a[2] << a[3];  // 1 3 5 9
```

### min_element(i, j)
Retourne un itérateur sur le **plus petit** élément entre `i` et `j`

```cpp
vector<int> a;

a.push_back(3);
a.push_back(1);
a.push_back(-2);
a.push_back(5);

cout << "min: " << *min_element(a.begin(), a.end());  // -2
```

### max_element(i, j)
Retourne un itérateur sur le **plus grand** élément entre `i` et `j`

```cpp
cout << "max: " << *max_element(a.begin(), a.end());  // 5
```

### Versions avancées : find_if, count_if

Ces fonctions prennent un **prédicat** (fonction de test) au lieu d'une valeur

---

# 3. SMART POINTERS

## Problématique

**Problème avec les pointeurs bruts :**
```cpp
void call() {
    Rectangle *rec = new Rectangle();
    // ... utilisation
}  // OUBLI de delete rec → FUITE MÉMOIRE !

int main() {
    while (true) {
        call();  // Fuite mémoire à chaque appel !
    }
    return 0;
}
// Résultat : CRASH (mémoire épuisée)
```

**Solution : Smart Pointers** = Pointeurs intelligents qui gèrent **automatiquement** la mémoire

---

## Caractéristiques générales

**Include nécessaire :**
```cpp
#include <memory>
```

**Fonctionnement :**
- Classes template qui **encapsulent** un pointeur brut
- **Libèrent automatiquement** la mémoire quand le pointeur sort de portée
- Plus besoin de `delete` !

**Avantages :**
- Évite les fuites mémoire
- Évite les double-free
- Code plus sûr et plus propre

---

## unique_ptr

### Caractéristiques

- **Possession exclusive** : UN SEUL pointeur vers l'objet à la fois
- **NE PEUT PAS être copié**
- Peut être **déplacé** (move)

### Déclaration et utilisation

```cpp
#include <memory>

unique_ptr<Rectangle> rec(new Rectangle(2, 3));

cout << rec->perimeter() << endl;  // Utilise -> comme un pointeur classique
```

**À la fin du scope :**
```cpp
{
    unique_ptr<Rectangle> rec(new Rectangle(2, 3));
    cout << rec->perimeter();
}  // rec est automatiquement détruit (delete appelé)
```

### Méthode reset()

Détruit l'objet actuel et peut le remplacer par un nouveau

```cpp
unique_ptr<Rectangle> rec(new Rectangle(2, 3));
cout << &rec << endl;           // 0x61ff0c
cout << rec->perimeter();       // 10

rec.reset(new Rectangle(4, 5)); // Détruit l'ancien, crée le nouveau
cout << &rec << endl;           // 0x61ff0c (même pointeur)
cout << rec->perimeter();       // 18
```

### Méthode move()

Transfère la possession à un autre unique_ptr

```cpp
unique_ptr<Rectangle> rec(new Rectangle(2, 3));
unique_ptr<Rectangle> rec2;

cout << rec->perimeter();   // 10

rec2 = move(rec);           // rec2 possède maintenant l'objet, rec devient invalide

cout << rec2->perimeter();  // 10
// cout << rec->perimeter();  // ERREUR : rec est invalide !
```

### Copie INTERDITE

```cpp
unique_ptr<Rectangle> rec(new Rectangle(2, 3));
unique_ptr<Rectangle> rec2;

rec2 = rec;  // ERREUR de compilation : copie interdite !
```

### Passage en paramètre

❌ **INTERDIT** : passage par valeur (copie)
```cpp
void call(unique_ptr<Rectangle> p) {  // ERREUR
    cout << p->perimeter();
}

int main() {
    unique_ptr<Rectangle> rec(new Rectangle(2, 3));
    call(rec);  // ERREUR de compilation
}
```

✅ **CORRECT** : passage par référence
```cpp
void call(unique_ptr<Rectangle> &p) {  // OK
    cout << p->perimeter();
}

int main() {
    unique_ptr<Rectangle> rec(new Rectangle(2, 3));
    call(rec);  // OK
}
```

---

## shared_ptr

### Caractéristiques

- **Possession partagée** : PLUSIEURS pointeurs vers le même objet
- **PEUT être copié**
- **Compteur de références** interne
- Objet détruit quand le compteur atteint 0

### Déclaration et utilisation

```cpp
shared_ptr<Rectangle> rec(new Rectangle(2, 3));
shared_ptr<Rectangle> rec2;

rec2 = rec;  // OK : copie autorisée !

cout << rec->perimeter();   // 10
cout << rec2->perimeter();  // 10
```

### Passage en paramètre

✅ **Passage par valeur** : OK (copie autorisée)
```cpp
void call(shared_ptr<Rectangle> p) {
    cout << p->perimeter();
}

int main() {
    shared_ptr<Rectangle> rec(new Rectangle(2, 3));
    call(rec);  // OK : la copie est faite
}
```

### Compteur de références : use_count()

```cpp
shared_ptr<Rectangle> rec(new Rectangle(2, 3));
cout << rec.use_count();    // 1

shared_ptr<Rectangle> rec2;
cout << rec.use_count();    // 1

rec2 = rec;                 // Copie
cout << rec.use_count();    // 2
cout << rec2.use_count();   // 2 (même compteur partagé)

call(rec);                  // Copie temporaire dans call()
// use_count passe à 3 pendant call(), puis redevient 2
cout << rec.use_count();    // 2
```

**Destruction :**
```cpp
{
    shared_ptr<Rectangle> rec(new Rectangle(2, 3));
    shared_ptr<Rectangle> rec2 = rec;
    // use_count = 2
}  // rec et rec2 détruits, use_count = 0 → objet détruit
```

---

## weak_ptr

### Caractéristiques

- Comme shared_ptr, mais **NE COMPTE PAS** dans le compteur de références
- **Ne possède pas** l'objet (observation seulement)
- Créé à partir d'un shared_ptr
- Évite les **références circulaires** (deadlock)

### Utilisation

```cpp
shared_ptr<Rectangle> rec(new Rectangle(2, 3));
cout << rec.use_count();     // 1

weak_ptr<Rectangle> rec2;
rec2 = rec;                  // OK
cout << rec.use_count();     // 1 (inchangé !)
```

**Cas d'usage :** Références circulaires

```cpp
class A {
public:
    shared_ptr<B> b_ptr;  // A possède B
};

class B {
public:
    weak_ptr<A> a_ptr;    // B observe A (ne le possède pas)
};
```

**Sans weak_ptr :**
- A possède B (use_count de B = 1)
- B possède A (use_count de A = 1)
- Quand on détruit les pointeurs externes, A et B ont toujours use_count > 0
- **Fuite mémoire !**

**Avec weak_ptr :**
- A possède B (use_count de B = 1)
- B observe A (use_count de A reste 0)
- Quand on détruit le pointeur externe vers A, use_count de A = 0 → A détruit → B détruit

---

## Bonnes pratiques

### Utiliser make_unique et make_shared

❌ **Ancien style** :
```cpp
unique_ptr<Rectangle> rec(new Rectangle(2, 3));
shared_ptr<Rectangle> rec2(new Rectangle(4, 5));
```

✅ **Nouveau style (recommandé)** :
```cpp
auto rec = make_unique<Rectangle>(2, 3);
auto rec2 = make_shared<Rectangle>(4, 5);
```

**Avantages :**
- Code plus clair (pas de `new` explicite)
- Meilleure sécurité en cas d'exception
- Optimisation (allocation unique pour shared_ptr)

### Le mot-clé auto

Déduit automatiquement le type de la variable

```cpp
auto rec = make_unique<Rectangle>(2, 3);
// Équivaut à: unique_ptr<Rectangle> rec = make_unique<Rectangle>(2, 3);

cout << rec->perimeter();  // 10
```

### Conversion unique_ptr → shared_ptr

✅ **Possible** :
```cpp
auto rec = make_unique<Rectangle>(2, 3);
shared_ptr<Rectangle> rec2 = move(rec);  // OK
```

❌ **Impossible** :
```cpp
auto rec = make_shared<Rectangle>(2, 3);
unique_ptr<Rectangle> rec2 = move(rec);  // ERREUR
```

### Custom deleters

Parfois on veut faire plus que juste `delete` lors de la destruction :

**Avec fonction :**
```cpp
void del(const Rectangle *r) {
    cout << "Bye!" << endl;
    delete r;
}

shared_ptr<Rectangle> rec(new Rectangle(2, 3), &del);
// À la destruction : affiche "Bye!" puis détruit
```

**Avec classe (functor) :**
```cpp
class DelRectangle {
public:
    void operator()(const Rectangle *r) {
        cout << "Bye!" << endl;
        delete r;
    }
};

unique_ptr<Rectangle, DelRectangle> rec(new Rectangle(2, 3), DelRectangle());
```

---

## Choix du bon smart pointer

### unique_ptr
**Quand l'utiliser :**
- Relation **1-à-1** (un seul propriétaire)
- Performance maximale
- Par défaut pour de nombreux développeurs

**Exemple :** Membre d'une classe qui possède exclusivement un autre objet

### shared_ptr
**Quand l'utiliser :**
- Relation **N-à-1** (plusieurs propriétaires)
- Possession partagée nécessaire
- Choix par défaut recommandé (puissant, flexible, sûr)

**Exemple :** Plusieurs objets partagent une ressource commune

### weak_ptr
**Quand l'utiliser :**
- Valeurs optionnelles
- Références circulaires
- Observer sans posséder

**Exemple :** Cache, observer pattern, graphes avec cycles

### Conversion entre smart pointers

```cpp
shared_ptr → weak_ptr  ✅
unique_ptr → shared_ptr  ✅
shared_ptr → unique_ptr  ❌
weak_ptr → shared_ptr  ❌
```

---

# CHECKLIST DE RÉVISION

## Templates

- [ ] Je comprends le principe de la programmation générique
- [ ] Je sais déclarer un template de fonction avec `template <typename T>`
- [ ] Je sais utiliser un template de fonction avec différents types
- [ ] Je comprends que le template est instancié à la compilation
- [ ] Je sais déclarer un template de classe
- [ ] Je sais implémenter les méthodes d'un template de classe (dans le .hpp)
- [ ] Je comprends pourquoi on ne peut pas séparer déclaration et implémentation
- [ ] Je sais utiliser plusieurs paramètres de template
- [ ] Je sais donner une valeur par défaut à un paramètre de template
- [ ] Je sais paramétrer une classe par une variable (et pas juste un type)
- [ ] Je comprends qu'une méthode template ne peut pas être virtuelle
- [ ] Je sais quand utiliser `typename` vs `class` dans un template

## STL - Containers

- [ ] Je connais les deux familles de containers (séquentiels vs associatifs)
- [ ] Je sais déclarer et utiliser un `vector<T>`
- [ ] Je connais les méthodes `push_back()`, `pop_back()`, `front()`, `back()`
- [ ] Je sais utiliser `deque` et ses méthodes `push_front()`, `pop_front()`
- [ ] Je comprends le fonctionnement de `stack` (LIFO) et ses méthodes `push()`, `pop()`, `top()`
- [ ] Je comprends le fonctionnement de `queue` (FIFO) et ses méthodes `push()`, `pop()`, `front()`
- [ ] Je sais utiliser `priority_queue` pour obtenir le maximum
- [ ] Je sais déclarer et utiliser une `map<KeyType, ValueType>`
- [ ] Je comprends que les éléments d'une map sont triés par clé
- [ ] Je connais les méthodes communes : `size()`, `empty()`, `clear()`, `swap()`
- [ ] Je sais que tous les containers ont un constructeur par défaut, de copie, et un opérateur d'affectation

## STL - Iterators

- [ ] Je comprends qu'un itérateur est un pointeur généralisé
- [ ] Je sais déclarer un itérateur : `vector<int>::iterator i`
- [ ] Je connais les méthodes `begin()` et `end()`
- [ ] Je sais que `end()` pointe APRÈS le dernier élément
- [ ] Je sais parcourir un container avec un itérateur
- [ ] Je sais utiliser `*` pour déréférencer un itérateur
- [ ] Je sais que pour une map, l'itérateur donne accès à `first` (clé) et `second` (valeur)
- [ ] Je sais utiliser `insert(i, val)` pour insérer à une position
- [ ] Je sais utiliser `insert(i, n, val)` pour insérer n fois
- [ ] Je sais utiliser `insert(i, j, k)` pour insérer une plage
- [ ] Je sais utiliser `erase(i)` pour supprimer un élément
- [ ] Je sais utiliser `erase(i, j)` pour supprimer une plage

## STL - Algorithms

- [ ] Je sais inclure `<algorithm>` pour utiliser les algorithmes
- [ ] Je sais utiliser `find(i, j, val)` pour chercher un élément
- [ ] Je comprends que `find()` retourne un itérateur
- [ ] Je sais utiliser `count(i, j, val)` pour compter les occurrences
- [ ] Je sais utiliser `sort(i, j)` pour trier
- [ ] Je sais utiliser `min_element(i, j)` et `max_element(i, j)`
- [ ] Je connais l'existence de `find_if()` et `count_if()` qui utilisent des prédicats

## Smart Pointers

- [ ] Je comprends le problème des fuites mémoire avec les pointeurs bruts
- [ ] Je sais qu'il faut inclure `<memory>` pour les smart pointers
- [ ] Je sais que les smart pointers gèrent automatiquement la mémoire
- [ ] Je sais déclarer un `unique_ptr<T>`
- [ ] Je comprends qu'un unique_ptr ne peut PAS être copié
- [ ] Je sais utiliser `reset()` pour remplacer l'objet pointé
- [ ] Je sais utiliser `move()` pour transférer la possession
- [ ] Je sais qu'un unique_ptr doit être passé par référence (pas par valeur)
- [ ] Je sais déclarer un `shared_ptr<T>`
- [ ] Je comprends qu'un shared_ptr PEUT être copié
- [ ] Je connais le compteur de références avec `use_count()`
- [ ] Je comprends qu'un objet est détruit quand use_count atteint 0
- [ ] Je sais qu'un shared_ptr peut être passé par valeur
- [ ] Je sais déclarer un `weak_ptr<T>`
- [ ] Je comprends qu'un weak_ptr n'affecte PAS le use_count
- [ ] Je comprends l'utilité du weak_ptr pour les références circulaires
- [ ] Je sais utiliser `make_unique<T>(args)` (recommandé)
- [ ] Je sais utiliser `make_shared<T>(args)` (recommandé)
- [ ] Je connais le mot-clé `auto` pour la déduction de type
- [ ] Je sais qu'on peut convertir unique_ptr → shared_ptr
- [ ] Je sais qu'on NE PEUT PAS convertir shared_ptr → unique_ptr
- [ ] Je comprends le concept de custom deleter
- [ ] Je sais quand utiliser unique_ptr vs shared_ptr vs weak_ptr

## Concepts transversaux

- [ ] Je comprends que les templates permettent d'écrire du code générique
- [ ] Je comprends que la STL utilise massivement les templates
- [ ] Je sais que les smart pointers sont des classes template
- [ ] Je comprends l'importance de la gestion automatique de la mémoire
- [ ] Je sais choisir le bon container selon mes besoins
- [ ] Je comprends la différence entre containers séquentiels et associatifs
- [ ] Je sais utiliser les itérateurs pour parcourir les containers
- [ ] Je sais utiliser les algorithmes de la STL au lieu de réinventer la roue

---

# ERREURS FRÉQUENTES À ÉVITER

## Templates

❌ **Séparer déclaration et implémentation**
```cpp
// MyClass.hpp
template <typename T>
class MyClass {
    void method();
};

// MyClass.cpp
template <typename T>
void MyClass<T>::method() { }  // ERREUR de linkage !
```

✅ **Tout dans le .hpp**
```cpp
// MyClass.hpp
template <typename T>
class MyClass {
    void method() { }  // Implémentation dans le .hpp
};
```

## Containers

❌ **Accès hors limites**
```cpp
vector<int> a;
cout << a[0];  // ERREUR : a est vide !
```

❌ **Oublier que end() est après le dernier**
```cpp
vector<int> a(3, 1);
vector<int>::iterator i = a.end();
cout << *i;  // ERREUR : end() est APRÈS le dernier élément !
```

✅ **Correct**
```cpp
vector<int> a(3, 1);
vector<int>::iterator i = a.end();
i--;
cout << *i;  // OK : on recule d'une position
```

❌ **Confondre pop() et top() pour stack/queue**
```cpp
stack<int> s;
s.push(5);
int x = s.pop();  // ERREUR : pop() ne retourne RIEN !
```

✅ **Correct**
```cpp
stack<int> s;
s.push(5);
int x = s.top();  // Consulte
s.pop();          // Puis supprime
```

❌ **Modifier un container pendant une itération**
```cpp
vector<int> a = {1, 2, 3, 4, 5};
for (auto i = a.begin(); i != a.end(); i++) {
    if (*i == 3) {
        a.erase(i);  // ERREUR : l'itérateur i devient invalide !
    }
}
```

✅ **Correct**
```cpp
vector<int> a = {1, 2, 3, 4, 5};
for (auto i = a.begin(); i != a.end(); ) {
    if (*i == 3) {
        i = a.erase(i);  // erase() retourne l'itérateur suivant
    } else {
        i++;
    }
}
```

## Iterators

❌ **Utiliser < au lieu de != pour les itérateurs**
```cpp
map<string, int> m;
// ...
for (auto i = m.begin(); i < m.end(); i++) {  // ERREUR : < non défini pour map
    // ...
}
```

✅ **Correct**
```cpp
for (auto i = m.begin(); i != m.end(); i++) {  // Toujours utiliser !=
    // ...
}
```

## Smart Pointers

❌ **Copier un unique_ptr**
```cpp
unique_ptr<int> p1(new int(5));
unique_ptr<int> p2 = p1;  // ERREUR de compilation
```

✅ **Correct**
```cpp
unique_ptr<int> p1(new int(5));
unique_ptr<int> p2 = move(p1);  // Transfer de possession
// p1 est maintenant invalide
```

❌ **Utiliser un pointeur après move()**
```cpp
unique_ptr<int> p1(new int(5));
unique_ptr<int> p2 = move(p1);
cout << *p1;  // ERREUR : p1 est invalide après move !
```

✅ **Correct**
```cpp
unique_ptr<int> p1(new int(5));
unique_ptr<int> p2 = move(p1);
cout << *p2;  // Utiliser p2
```

❌ **Mélanger pointeurs bruts et smart pointers**
```cpp
Rectangle* raw = new Rectangle(2, 3);
unique_ptr<Rectangle> smart(raw);
delete raw;  // ERREUR : double free quand smart sera détruit !
```

✅ **Correct**
```cpp
auto smart = make_unique<Rectangle>(2, 3);
// Pas de pointeur brut, tout est géré automatiquement
```

❌ **Créer plusieurs shared_ptr indépendants sur le même objet**
```cpp
Rectangle* raw = new Rectangle(2, 3);
shared_ptr<Rectangle> p1(raw);
shared_ptr<Rectangle> p2(raw);  // ERREUR : deux compteurs indépendants !
// Double free à la destruction
```

✅ **Correct**
```cpp
shared_ptr<Rectangle> p1(new Rectangle(2, 3));
shared_ptr<Rectangle> p2 = p1;  // Partage le même compteur
```

❌ **Oublier weak_ptr pour les références circulaires**
```cpp
class Node {
public:
    shared_ptr<Node> next;
    shared_ptr<Node> prev;  // Référence circulaire → fuite mémoire !
};
```

✅ **Correct**
```cpp
class Node {
public:
    shared_ptr<Node> next;
    weak_ptr<Node> prev;    // Pas de référence circulaire
};
```

## STL en général

❌ **Ne pas vérifier si find() a trouvé l'élément**
```cpp
vector<int> a = {1, 2, 3};
auto it = find(a.begin(), a.end(), 5);
cout << *it;  // ERREUR : 5 n'existe pas, it == a.end()
```

✅ **Correct**
```cpp
vector<int> a = {1, 2, 3};
auto it = find(a.begin(), a.end(), 5);
if (it != a.end()) {
    cout << *it;
} else {
    cout << "Non trouvé" << endl;
}
```

❌ **Oublier d'inclure les bons headers**
```cpp
vector<int> a;  // ERREUR : #include <vector> manquant
```

✅ **Correct**
```cpp
#include <vector>
vector<int> a;
```

---

## Résumé des includes essentiels

```cpp
#include <vector>       // vector
#include <deque>        // deque
#include <stack>        // stack
#include <queue>        // queue, priority_queue
#include <map>          // map, multimap
#include <set>          // set, multiset
#include <algorithm>    // find, count, sort, min_element, max_element
#include <memory>       // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
```

---

**Bon courage pour vos révisions ! 🚀**