# Fiches de Révision C++ - Format Rapide

## Mode d'emploi
- Chaque fiche = 1 concept clé
- Format : Question/Réponse
- À réviser avant l'examen

---

# FICHE 1 : Input/Output

## cout (sortie)
```cpp
cout << "texte" << variable << endl;
```
- `<<` : opérateur d'insertion
- `endl` : retour ligne + flush
- Chaînage possible

## cin (entrée)
```cpp
cin >> variable;
getline(cin, stringVar);  // Pour ligne complète
cin.ignore();  // Nettoyer le buffer
```

**Piège :** Ne pas oublier `cin.ignore()` après `cin >>` avant `getline()`

---

# FICHE 2 : Type bool

```cpp
bool isValid = true;  // ou false
```

**Opérateurs retournant bool :**
- Logiques : `&&`, `||`, `!`
- Comparaisons : `==`, `!=`, `<`, `>`, `<=`, `>=`

**Conversion :**
- 0 → false
- Tout autre nombre → true

---

# FICHE 3 : Références

## Déclaration
```cpp
int x = 10;
int &ref = x;  // ref est un ALIAS de x
ref = 20;      // x vaut maintenant 20
```

## vs Pointeurs
| Référence | Pointeur |
|-----------|----------|
| `int &ref = x;` | `int *ptr = &x;` |
| Pas de déréférencement | `*ptr` pour accéder |
| Ne peut pas changer de cible | Peut pointer ailleurs |
| DOIT être initialisée | Peut être NULL |

---

# FICHE 4 : new / delete

## Simple
```cpp
int *ptr = new int;       // Allouer
int *ptr = new int(42);   // Allouer + initialiser
delete ptr;               // Libérer
```

## Tableau
```cpp
int *tab = new int[10];   // Allouer tableau
delete[] tab;             // Libérer tableau
```

**RÈGLE D'OR :**
- `new` → `delete`
- `new[]` → `delete[]`
- Ne JAMAIS mélanger !

---

# FICHE 5 : Tableaux 2D dynamiques

```cpp
// Allocation
int **tab = new int*[lines];
for (int i = 0; i < lines; i++) {
    tab[i] = new int[cols];
}

// Utilisation
tab[i][j] = value;

// Libération (ordre inverse !)
for (int i = 0; i < lines; i++) {
    delete[] tab[i];
}
delete[] tab;
```

---

# FICHE 6 : Classe string

```cpp
#include <string>

string s = "Hello";
s.length()           // Longueur
s[i]                 // Accès caractère
s1 + s2              // Concaténation
s1 == s2             // Comparaison
s1 < s2              // Ordre alphabétique
```

**Entrée :**
- `cin >> s;` → lit jusqu'à espace
- `getline(cin, s);` → lit toute la ligne

---

# FICHE 7 : Arguments par défaut

```cpp
// .hpp UNIQUEMENT
void func(int a, int b = 5, int c = 10);

// .cpp (pas de valeurs)
void func(int a, int b, int c) { }

// Appels
func(1, 2, 3);  // a=1, b=2, c=3
func(1, 2);     // a=1, b=2, c=10
func(1);        // a=1, b=5, c=10
```

**Règle :** Arguments avec défaut à DROITE

---

# FICHE 8 : Surcharge de fonctions

```cpp
void display(int x);
void display(double x);
void display(string x);
void display(int x, int y);
```

**Distinction par :**
- Nombre de paramètres
- Type des paramètres
- Ordre des paramètres

**Interdit :** Type de retour seul ne suffit PAS

---

# FICHE 9 : Passage d'arguments

## Par valeur (copie)
```cpp
void func(int x) { }  // Ne modifie pas l'original
```

## Par pointeur
```cpp
void func(int *x) { *x = 10; }  // Modifie l'original
func(&a);  // Appel
```

## Par référence
```cpp
void func(int &x) { x = 10; }  // Modifie l'original
func(a);  // Appel (pas de &)
```

## Par référence constante
```cpp
void func(const int &x) { }  // Lecture seule, pas de copie
```

**Quand utiliser quoi ?**
- Valeur : petits types, pas de modification
- Référence : modification nécessaire
- Référence const : objets complexes, lecture seule

---

# FICHE 10 : Structure de classe

```cpp
class ClassName {
private:           // Par défaut
    int attribute;

public:
    ClassName();           // Constructeur
    ~ClassName();          // Destructeur
    void method();
    void method() const;   // Ne modifie pas

    static int classAttr;
    static void classMethod();
};
```

**Encapsulation :** Attributs privés + Getters/Setters publics

---

# FICHE 11 : .hpp / .cpp

## .hpp (déclaration)
```cpp
#ifndef MYCLASS_HPP
#define MYCLASS_HPP

class MyClass {
    int attr;
public:
    MyClass();
    void method();
};

#endif
```

**JAMAIS** de `using namespace std;` dans .hpp !

## .cpp (implémentation)
```cpp
#include "MyClass.hpp"
using namespace std;  // OK ici

MyClass::MyClass() { }

void MyClass::method() { }
```

---

# FICHE 12 : Constructeurs

## Par défaut
```cpp
MyClass();
MyClass::MyClass() : attr1(0), attr2("") { }
```

## Avec paramètres
```cpp
MyClass(int a, string b);
MyClass::MyClass(int a, string b) : attr1(a), attr2(b) { }
```

**Liste d'initialisation : TOUJOURS PRÉFÉRER**

## Avec défauts
```cpp
MyClass(int a = 0, string b = "");  // Sert aussi de constructeur par défaut
```

---

# FICHE 13 : Destructeur

```cpp
~MyClass();

MyClass::~MyClass() {
    delete ptr;  // Libérer pointeurs
}
```

**Appelé automatiquement :**
- Fin de portée (objet)
- `delete` (pointeur vers objet)

**Créer si :**
- Classe contient des pointeurs
- Besoin d'actions spéciales (affichage, log)

---

# FICHE 14 : Pointeur this

```cpp
class MyClass {
    int x;
public:
    void setX(int x) {
        this->x = x;  // Distinguer attribut et paramètre
    }

    MyClass& chainable() {
        return *this;  // Retourner l'objet pour chaînage
    }
};

// Utilisation
obj.chainable().setX(5);
```

- `this` : pointeur vers objet courant
- `*this` : objet lui-même

---

# FICHE 15 : static

## Attribut de classe
```cpp
// .hpp
class MyClass {
    static int counter;
};

// .cpp - INITIALISATION OBLIGATOIRE
int MyClass::counter = 0;

// Accès
MyClass::counter;  // Pas besoin d'objet
```

## Méthode de classe
```cpp
static int getCounter();

int MyClass::getCounter() {
    return counter;  // Seulement membres static
    // return x;  // ERREUR : x n'est pas static
}

// Appel
MyClass::getCounter();
```

---

# FICHE 16 : Méthodes const

```cpp
int getValue() const {
    return value;
    // value = 10;  // ERREUR : modification interdite
}
```

**Avantages :**
- Garantit non-modification
- Appelable sur objets const
- Documentation du contrat

**Getters = toujours const**

---

# FICHE 17 : Tableaux d'objets

## Statique
```cpp
MyClass arr[5];  // Constructeur par défaut × 5

MyClass arr[3] = {
    MyClass(1),
    MyClass(2),
    MyClass(3)
};
```

## Dynamique
```cpp
MyClass *arr = new MyClass[5];  // Constructeur par défaut obligatoire
delete[] arr;  // Destructeur × 5
```

## Pointeurs vers objets
```cpp
MyClass **arr = new MyClass*[3];
arr[0] = new MyClass(1);
arr[1] = new MyClass(2);
arr[2] = new MyClass(3);

for (int i = 0; i < 3; i++)
    delete arr[i];
delete[] arr;
```

---

# FICHE 18 : Accès aux membres

## Objet
```cpp
MyClass obj;
obj.method();
obj.attribute;  // Si public
```

## Pointeur
```cpp
MyClass *ptr = new MyClass();
ptr->method();
(*ptr).method();  // Équivalent mais moins lisible
```

**Règle simple :**
- `.` pour objets
- `->` pour pointeurs

---

# FICHE 19 : friend

```cpp
class MyClass {
private:
    int secret;

    friend void externalFunc(MyClass &obj);
    friend class OtherClass;
};

void externalFunc(MyClass &obj) {
    cout << obj.secret;  // OK : friend
}
```

**À éviter** : violation d'encapsulation
**Utile pour** : opérateurs surchargés

---

# FICHE 20 : Constructeur de copie

## Problème (shallow copy)
```cpp
MyClass a(5);
MyClass b = a;  // Les pointeurs pointent au même endroit !
```

## Solution (deep copy)
```cpp
// .hpp
MyClass(const MyClass &other);

// .cpp
MyClass::MyClass(const MyClass &other) {
    attr = other.attr;
    ptr = new int(*other.ptr);  // Copier la VALEUR pointée
}
```

**Appelé quand :**
- `MyClass b = a;`
- `MyClass b(a);`
- Passage par valeur
- Retour par valeur

---

# FICHE 21 : Opérateur d'affectation

```cpp
// .hpp
MyClass& operator=(const MyClass &other);

// .cpp
MyClass& MyClass::operator=(const MyClass &other) {
    if (this != &other) {  // 1. Éviter auto-affectation
        delete ptr;        // 2. Libérer ancien
        ptr = new int(*other.ptr);  // 3. Copier nouveau
    }
    return *this;  // 4. Retourner pour chaînage
}
```

**vs Constructeur de copie :**
- Copie : objet n'existe pas encore
- Affectation : objet existe déjà

---

# FICHE 22 : OCCF

**Orthodox Canonical Class Form**

**Obligatoire si la classe contient des pointeurs !**

```cpp
class MyClass {
    int *ptr;
public:
    MyClass();                        // 1. Constructeur par défaut
    MyClass(const MyClass &other);    // 2. Constructeur de copie
    MyClass& operator=(const MyClass&); // 3. Opérateur d'affectation
    ~MyClass();                       // 4. Destructeur
};
```

**Mémoire sécurisée = OCCF**

---

# FICHE 23 : Composition

**"A un" - Possession forte**

```cpp
class Brain { };

class Student {
    Brain brain;  // Objet directement (pas pointeur)
public:
    Student() : brain() { }
    // Brain créé et détruit automatiquement
};
```

**Caractéristiques :**
- Composant n'existe pas sans composite
- Composite crée et détruit
- Attribut = objet

**UML :** `◆` (losange plein)

---

# FICHE 24 : Agrégation

**"Utilise un" - Référence faible**

```cpp
class File { };

class Email {
    File *attachment;  // Pointeur
public:
    Email(File *f) : attachment(f) { }
    ~Email() {
        // NE PAS delete attachment !
    }
};
```

**Caractéristiques :**
- Composant existe indépendamment
- Agrégat ne crée ni ne détruit
- Attribut = pointeur

**UML :** `◇` (losange vide)

---

# FICHE 25 : Composition vs Agrégation

| | Composition | Agrégation |
|---|---|---|
| **Lien** | Fort | Faible |
| **Existence** | Dépendante | Indépendante |
| **Création** | Par composite | Externe |
| **Destruction** | Par composite | Externe |
| **Type** | Objet | Pointeur |
| **UML** | ◆ | ◇ |

**Exemples :**
- Composition : Voiture ◆─ Moteur
- Agrégation : Cours ◇─ Étudiant

---

# FICHE 26 : Opérateur ::

**Résolution de portée**

```cpp
// Classe
MyClass::method()
MyClass::staticAttr

// Namespace
std::cout
std::string

// Implémentation
void MyClass::method() { }
```

---

# FICHE 27 : Erreurs fréquentes

## new/delete mismatch
```cpp
int *p = new int[10];
delete p;  // ❌ Devrait être delete[]
```

## Shallow copy
```cpp
MyClass::MyClass(const MyClass &other) {
    ptr = other.ptr;  // ❌ Même adresse !
}
```

## Static non initialisé
```cpp
// .cpp
// int MyClass::counter = 0;  // ❌ Oublié !
```

## using dans .hpp
```cpp
// MyClass.hpp
using namespace std;  // ❌ Pollue tout
```

## Auto-affectation
```cpp
MyClass& operator=(const MyClass &other) {
    delete ptr;
    ptr = new int(*other.ptr);  // ❌ Si a = a, bug !
    return *this;
}
```

---

# FICHE 28 : Checklist avant examen

## Chapitre 1
- [ ] `cin`/`cout` avec `<<` et `>>`
- [ ] Type `bool`
- [ ] Références avec `&`
- [ ] `new`/`delete` et `new[]`/`delete[]`
- [ ] Classe `string` et opérations
- [ ] Arguments par défaut
- [ ] Surcharge de fonctions
- [ ] Passage par valeur/pointeur/référence/référence const

## Chapitre 2
- [ ] Structure classe (private/public)
- [ ] Séparation .hpp/.cpp
- [ ] Include guards
- [ ] Opérateur `::`
- [ ] Constructeurs (défaut, paramètres, liste init)
- [ ] Destructeur
- [ ] Pointeur `this`
- [ ] `static` (attributs et méthodes)
- [ ] Méthodes `const`
- [ ] Tableaux d'objets
- [ ] `.` vs `->`

## Chapitre 3
- [ ] Constructeur de copie
- [ ] Opérateur d'affectation
- [ ] Les 4 éléments de l'OCCF
- [ ] Différence composition/agrégation
- [ ] Implémentation composition (objet)
- [ ] Implémentation agrégation (pointeur)

---

# ANTISÈCHES RAPIDES

## Template constructeur
```cpp
MyClass::MyClass() : attr1(val1), attr2(val2) {
    // Code supplémentaire
}
```

## Template destructeur
```cpp
MyClass::~MyClass() {
    delete ptr;
    delete[] array;
}
```

## Template copie
```cpp
MyClass::MyClass(const MyClass &o) : attr(o.attr) {
    ptr = new Type(*o.ptr);
}
```

## Template affectation
```cpp
MyClass& MyClass::operator=(const MyClass &o) {
    if (this != &o) {
        delete ptr;
        ptr = new Type(*o.ptr);
    }
    return *this;
}
```

## Template OCCF complet
```cpp
class MyClass {
    Type *ptr;
public:
    MyClass() : ptr(nullptr) { }
    MyClass(const MyClass &o) { ptr = new Type(*o.ptr); }
    MyClass& operator=(const MyClass &o) {
        if (this != &o) {
            delete ptr;
            ptr = new Type(*o.ptr);
        }
        return *this;
    }
    ~MyClass() { delete ptr; }
};
```

---

# MNÉMOTECHNIQUES

## new/delete
**N**ew → **D**elete
**N**ew**[]** → **D**elete**[]**

## OCCF
**4D** : Défaut, Destructeur, Duplication (copie), D=affectation

## Composition vs Agrégation
- **Composition** = **Cœur** (ne peut exister seul)
- **Agrégation** = **Ami** (existe indépendamment)

## this
- `this` = **T**e **H**pointeris vers l'objet **I**ci **S**itué
- `*this` = l'objet lui-même

## const
**C**annot **O**bviously **N**ot **S**et **T**hings

## static
**S**hared **T**hroughout **A**ll **T**he **I**nstances **C**lass

---

**Imprimez ces fiches et révisez-les régulièrement ! 📚**