# Résumé Complet C++ - Chapitres 1, 2 et 3

## Table des matières
1. [Chapitre 1 : Transition C → C++](#chapitre-1--transition-c--c)
2. [Chapitre 2 : Déclaration de Classes et Objets](#chapitre-2--déclaration-de-classes-et-objets)
3. [Chapitre 3 : Pointeurs et Références avec Objets](#chapitre-3--pointeurs-et-références-avec-objets)
4. [Checklist de révision](#checklist-de-révision)

---

# CHAPITRE 1 : Transition C → C++

## 1. Opérateurs d'Entrée/Sortie (I/O)

### Includes nécessaires
```cpp
#include <iostream>  // Pour cin, cout, cerr, clog
#include <string>    // Pour la classe string
using namespace std; // Évite d'écrire std:: partout
```

### Classes de flux
- **`std::istream`** : gère les flux d'entrée
- **`std::ostream`** : gère les flux de sortie
- **`iostream`** : hérite de istream et ostream

### Objets de flux standards
```cpp
cout  // Sortie standard (écran)
cin   // Entrée standard (clavier)
cerr  // Sortie d'erreur standard
clog  // Sortie pour logging
```

### Opérateurs
- **`<<`** : opérateur d'insertion (sortie)
- **`>>`** : opérateur d'extraction (entrée)

### Sortie standard (cout)
```cpp
cout << "Texte" << endl;           // endl = retour à la ligne + flush
cout << "Valeur: " << variable << endl;
cout << "x = " << x << ", y = " << y << endl;  // Chaînage
```

**Avantages par rapport à printf :**
- Pas besoin de spécifier le type (%d, %s, etc.)
- Opérateurs surchargeables pour les objets personnalisés
- Type-safe (vérifié à la compilation)

### Entrée standard (cin)
```cpp
int age;
string nom;

cin >> age;              // Lit un entier
cin >> nom;              // Lit jusqu'au premier espace/tab/newline
getline(cin, nom);       // Lit toute la ligne (inclut les espaces)

// Chaînage
cin >> prenom >> nom >> age;
```

**Attention au buffer :**
```cpp
int age;
string nom;
cin >> age;           // Laisse le '\n' dans le buffer
cin.ignore();         // IMPORTANT : nettoyer le buffer
getline(cin, nom);    // Maintenant ça fonctionne
```

---

## 2. Variables

### Type bool (nouveau en C++)
```cpp
bool isValid = true;   // true ou false (pas 0 ou 1)
bool isEmpty = false;

if (isValid) {         // Pas besoin de == true
    // ...
}
```

**Opérateurs retournant bool :**
```cpp
&&, ||, !              // ET, OU, NON logiques
==, !=                 // Égalité, différence
<, >, <=, >=           // Comparaisons
```

**Conversion implicite :**
- `0` → `false`
- Tout autre nombre → `true`

### Déclaration de variables

**En C (ancien) :**
```cpp
int main() {
    int x, y, z;  // Toutes les déclarations au début

    x = 5;
    // ... code
    return 0;
}
```

**En C++ (moderne) :**
```cpp
int main() {
    // Déclarer au moment de l'utilisation
    int x = 5;

    // ... code

    int y = 10;  // Déclaration plus tard, OK !

    return 0;
}
```

**Portée et durée de vie :**
```cpp
{
    int x = 5;     // x existe dans ce bloc
    // ...
}                  // x est détruit ici

for (int i = 0; i < 10; i++) {
    // i existe seulement dans la boucle
}
// i n'existe plus ici
```

### Références

**Concept :** Un alias pour une variable existante

```cpp
int x = 10;
int &ref = x;    // ref est une référence à x (alias)

ref = 20;        // Modifie x
cout << x;       // Affiche 20
```

**Caractéristiques importantes :**
- Une référence DOIT être initialisée à la déclaration
- Une référence ne peut pas être réaffectée à une autre variable
- `&` ici n'est PAS l'opérateur d'adresse

```cpp
int a = 5;
int b = 10;
int &ref = a;    // ref pointe vers a

ref = b;         // Copie la VALEUR de b dans a (a devient 10)
                 // ref pointe toujours vers a !
```

**Différence avec les pointeurs :**
```cpp
// Pointeur
int *ptr = &x;   // ptr contient l'adresse de x
*ptr = 20;       // Déréférencement nécessaire
ptr = &y;        // Peut pointer vers autre chose

// Référence
int &ref = x;    // ref EST x (alias)
ref = 20;        // Pas de déréférencement
                 // Impossible de référencer autre chose
```

---

## 3. Gestion Mémoire Dynamique

### Ancien style C (à éviter en C++)
```cpp
int *ptr = (int*)malloc(sizeof(int));
free(ptr);

int *tab = (int*)malloc(10 * sizeof(int));
free(tab);
```

### Nouveau style C++
```cpp
// Allouer
int *ptr = new int;           // Alloue un int
int *ptr = new int(42);       // Alloue et initialise à 42

// Libérer
delete ptr;                    // Libère un seul élément
```

### Tableaux dynamiques 1D
```cpp
// Allouer
int *tab = new int[10];       // Tableau de 10 entiers

// Utiliser
tab[0] = 5;
tab[1] = 10;

// Libérer
delete[] tab;                  // ATTENTION : delete[] pour les tableaux !
```

**RÈGLE IMPORTANTE :**
- `new` → `delete`
- `new[]` → `delete[]`
- Ne JAMAIS mélanger !

### Tableaux dynamiques 2D
```cpp
int lines = 3;
int cols = 4;

// 1. Créer le tableau de pointeurs (les lignes)
int **tab = new int*[lines];

// 2. Créer chaque ligne
for (int i = 0; i < lines; i++) {
    tab[i] = new int[cols];
}

// 3. Utiliser
tab[0][0] = 5;
tab[1][2] = 10;

// 4. Libérer dans l'ordre inverse !
for (int i = 0; i < lines; i++) {
    delete[] tab[i];  // Libérer chaque ligne
}
delete[] tab;         // Libérer le tableau de pointeurs
```

**Schéma mémoire :**
```
tab → [ptr0] → [int][int][int][int]
      [ptr1] → [int][int][int][int]
      [ptr2] → [int][int][int][int]
```

---

## 4. Strings (classe string)

### Include
```cpp
#include <string>
using namespace std;
```

### Déclaration et initialisation
```cpp
string str1;                    // Chaîne vide ""
string str2 = "Hello";          // Initialisation
string str3("World");           // Constructeur
string str4 = str2;             // Copie
```

### Entrée/Sortie
```cpp
string nom;

cin >> nom;              // Lit jusqu'à espace/tab/newline
getline(cin, nom);       // Lit toute la ligne (avec espaces)

cout << nom << endl;     // Affichage
```

### Concaténation
```cpp
string a = "Hello";
string b = "World";
string c = a + " " + b;     // "Hello World"

c += "!";                   // c = c + "!"
```

### Comparaison
```cpp
string a = "abc";
string b = "abc";
string c = "xyz";

if (a == b) { }    // true - égalité
if (a != c) { }    // true - différence
if (a < c) { }     // true - ordre alphabétique (ASCII)
if (c > a) { }     // true
```

**Ordre alphabétique selon ASCII :**
- Majuscules < Minuscules
- "Apple" < "apple"
- "abc" < "abd"

### Longueur
```cpp
string str = "Hello";
int len = str.length();    // 5
// ou
int len2 = str.size();     // Équivalent
```

### Accès aux caractères
```cpp
string str = "Hello";

char c = str[0];        // 'H'
char c2 = str[4];       // 'o'

// Modification
str[0] = 'h';           // str devient "hello"

// Parcours
for (int i = 0; i < str.length(); i++) {
    cout << str[i] << endl;
}
```

---

## 5. Fonctions

### Arguments par défaut

**Déclaration (.hpp ou début du fichier) :**
```cpp
void display(int a, int b = 5, int c = 10);  // Valeurs par défaut
```

**Implémentation (.cpp) :**
```cpp
void display(int a, int b, int c) {  // PAS de valeurs ici !
    cout << a << " " << b << " " << c << endl;
}
```

**Utilisation :**
```cpp
display(1, 2, 3);    // a=1, b=2, c=3
display(1, 2);       // a=1, b=2, c=10 (défaut)
display(1);          // a=1, b=5, c=10 (défauts)
// display();        // ERREUR : 'a' n'a pas de défaut
```

**RÈGLES IMPORTANTES :**
1. Les paramètres avec défaut doivent être À DROITE
2. Les valeurs par défaut sont spécifiées UNIQUEMENT dans le prototype
3. Une fois qu'un paramètre a une valeur par défaut, tous ceux à sa droite doivent en avoir

```cpp
// VALIDE
void func(int a, int b = 5, int c = 10);
void func(int a = 1, int b = 5, int c = 10);

// INVALIDE
void func(int a = 1, int b, int c = 10);  // ERREUR !
void func(int a = 1, int b, int c);       // ERREUR !
```

### Surcharge de fonctions (Function Overloading)

**Concept :** Plusieurs fonctions avec le même nom mais des signatures différentes

```cpp
void display(int x) {
    cout << "Entier: " << x << endl;
}

void display(double x) {
    cout << "Double: " << x << endl;
}

void display(string x) {
    cout << "String: " << x << endl;
}

void display(int x, int y) {
    cout << "Deux entiers: " << x << ", " << y << endl;
}
```

**Utilisation :**
```cpp
display(5);           // Appelle display(int)
display(3.14);        // Appelle display(double)
display("Hello");     // Appelle display(string)
display(1, 2);        // Appelle display(int, int)
```

**Le compilateur choisit la bonne fonction selon :**
1. Le nombre de paramètres
2. Le type des paramètres
3. L'ordre des paramètres

**ATTENTION :**
```cpp
// INVALIDE : le type de retour seul ne suffit PAS
int getValue();
double getValue();  // ERREUR : même signature !

// INVALIDE : les noms de paramètres ne comptent pas
void func(int x);
void func(int y);   // ERREUR : même signature !
```

### Passage d'arguments

#### Par valeur (copie)
```cpp
void modifyValue(int x) {
    x = 100;  // Modifie la copie, pas l'original
}

int main() {
    int a = 5;
    modifyValue(a);
    cout << a;  // Affiche 5 (inchangé)
}
```

#### Par pointeur (style C)
```cpp
void modifyPointer(int *x) {
    *x = 100;  // Modifie l'original via le pointeur
}

int main() {
    int a = 5;
    modifyPointer(&a);  // Passer l'adresse
    cout << a;          // Affiche 100 (modifié)
}
```

#### Par référence (style C++)
```cpp
void modifyReference(int &x) {
    x = 100;  // Modifie l'original directement
}

int main() {
    int a = 5;
    modifyReference(a);  // Pas besoin de &
    cout << a;           // Affiche 100 (modifié)
}
```

#### Par référence constante (lecture seule)
```cpp
void displayReference(const int &x) {
    cout << x;
    // x = 100;  // ERREUR : x est const
}

int main() {
    int a = 5;
    displayReference(a);  // Efficace et sûr
}
```

**Quand utiliser quoi ?**
- **Par valeur** : petits types (int, char, bool) qu'on ne veut pas modifier
- **Par référence** : quand on veut modifier l'argument
- **Par référence constante** : objets complexes (string, classes) qu'on ne veut pas modifier (évite la copie coûteuse)
- **Par pointeur** : rarement en C++ moderne (sauf interaction avec C ou pointeurs optionnels/NULL)

---

# CHAPITRE 2 : Déclaration de Classes et Objets

## 1. Déclaration de classe

### Syntaxe de base
```cpp
class ClassName {
private:           // Membres privés (par défaut)
    // Attributs
    int attribute1;
    string attribute2;

public:            // Membres publics
    // Constructeurs
    ClassName();
    ClassName(int a, string b);

    // Destructeur
    ~ClassName();

    // Méthodes
    void method1();
    int method2() const;  // Ne modifie pas les attributs

    // Getters/Setters
    int getAttribute1() const;
    void setAttribute1(int value);
};
```

**Visibilité par défaut :**
- Dans une `class` : `private`
- Dans une `struct` : `public`

### Principe d'encapsulation
```cpp
class BankAccount {
private:
    double balance;  // PRIVÉ : protégé contre modifications non contrôlées

public:
    // GETTERS : lecture contrôlée
    double getBalance() const {
        return balance;
    }

    // SETTERS : modification contrôlée avec validation
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
        }
    }

    void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
        }
    }
};
```

---

## 2. Séparation en modules (.hpp / .cpp)

### Structure recommandée
```
projet/
├── main.cpp
├── BankAccount.hpp    // Déclaration
└── BankAccount.cpp    // Implémentation
```

### Fichier .hpp (Header)
```cpp
#ifndef BANKACCOUNT_HPP  // Include guards (protection double inclusion)
#define BANKACCOUNT_HPP

#include <string>
// Pas de "using namespace std;" dans les headers !

class BankAccount {
private:
    std::string owner;
    double balance;

public:
    // Constructeurs
    BankAccount();
    BankAccount(std::string owner, double balance);

    // Destructeur
    ~BankAccount();

    // Méthodes
    void deposit(double amount);
    void withdraw(double amount);
    double getBalance() const;
    std::string getOwner() const;
};

#endif  // BANKACCOUNT_HPP
```

**Include guards :** Empêchent l'inclusion multiple du même fichier

### Fichier .cpp (Implementation)
```cpp
#include "BankAccount.hpp"
#include <iostream>

using namespace std;  // OK dans les .cpp

// Constructeur par défaut
BankAccount::BankAccount() {
    owner = "Unknown";
    balance = 0.0;
}

// Constructeur avec paramètres
BankAccount::BankAccount(string owner, double balance) {
    this->owner = owner;
    this->balance = balance;
}

// Destructeur
BankAccount::~BankAccount() {
    cout << "Account destroyed" << endl;
}

// Méthodes
void BankAccount::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

void BankAccount::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
    }
}

double BankAccount::getBalance() const {
    return balance;
}

string BankAccount::getOwner() const {
    return owner;
}
```

### Fichier main.cpp
```cpp
#include <iostream>
#include "BankAccount.hpp"

using namespace std;

int main() {
    BankAccount account("John Doe", 1000.0);

    account.deposit(500);
    account.withdraw(200);

    cout << "Owner: " << account.getOwner() << endl;
    cout << "Balance: " << account.getBalance() << endl;

    return 0;
}
```

---

## 3. Constructeurs

### Constructeur par défaut
```cpp
// .hpp
class Person {
    string name;
    int age;
public:
    Person();  // Constructeur par défaut
};

// .cpp - Style 1
Person::Person() {
    name = "Unknown";
    age = 0;
}

// .cpp - Style 2 (liste d'initialisation - PRÉFÉRÉ)
Person::Person() : name("Unknown"), age(0) {
    // Corps vide ou code supplémentaire
}
```

**Liste d'initialisation :**
- Plus efficace (initialisation directe, pas d'affectation)
- Obligatoire pour les références et les constantes
- Obligatoire pour les attributs qui sont des objets sans constructeur par défaut

### Constructeur avec paramètres
```cpp
// .hpp
class Person {
    string name;
    int age;
public:
    Person(string n, int a);
};

// .cpp - Style 1
Person::Person(string n, int a) {
    name = n;
    age = a;
}

// .cpp - Style 2 (liste d'initialisation - PRÉFÉRÉ)
Person::Person(string n, int a) : name(n), age(a) {
}
```

### Constructeur avec valeurs par défaut
```cpp
// .hpp
class Person {
    string name;
    int age;
public:
    Person(string n = "Unknown", int a = 0);  // Valeurs par défaut
};

// .cpp
Person::Person(string n, int a) : name(n), age(a) {
}

// Utilisation
Person p1;                    // name="Unknown", age=0
Person p2("Alice");           // name="Alice", age=0
Person p3("Bob", 25);         // name="Bob", age=25
```

### Surcharge de constructeurs
```cpp
class Rectangle {
    int width;
    int height;
public:
    Rectangle();                      // Par défaut
    Rectangle(int side);              // Carré
    Rectangle(int w, int h);          // Rectangle quelconque
};

Rectangle::Rectangle() : width(0), height(0) { }
Rectangle::Rectangle(int side) : width(side), height(side) { }
Rectangle::Rectangle(int w, int h) : width(w), height(h) { }

// Utilisation
Rectangle r1;           // 0x0
Rectangle r2(5);        // Carré 5x5
Rectangle r3(3, 7);     // Rectangle 3x7
```

**IMPORTANT :**
- Si aucun constructeur n'est défini, le compilateur en génère un par défaut
- Dès qu'un constructeur est défini, le compilateur ne génère plus le constructeur par défaut
- Il faut donc le définir explicitement si nécessaire

---

## 4. Destructeur

### Rôle
- Libérer les ressources (mémoire dynamique, fichiers, connexions, etc.)
- Appelé automatiquement à la fin de vie de l'objet
- Appelé explicitement avec `delete` pour les objets dynamiques

### Syntaxe
```cpp
// .hpp
class MyClass {
    int *data;
public:
    MyClass();
    ~MyClass();  // Destructeur : nom de la classe précédé de ~
};

// .cpp
MyClass::MyClass() {
    data = new int[100];  // Allocation
}

MyClass::~MyClass() {
    delete[] data;        // Libération OBLIGATOIRE
    cout << "Destructor called" << endl;
}
```

**Caractéristiques :**
- Même nom que la classe avec `~` devant
- Pas de paramètres
- Pas de type de retour (même pas void)
- Une seule version possible (pas de surcharge)

### Quand créer un destructeur ?
```cpp
// PAS BESOIN de destructeur (compilateur le génère correctement)
class Simple {
    int x;
    string name;
};

// BESOIN de destructeur (contient un pointeur)
class Dynamic {
    int *data;
public:
    Dynamic() {
        data = new int[10];
    }
    ~Dynamic() {
        delete[] data;  // OBLIGATOIRE !
    }
};
```

### Appel du destructeur
```cpp
{
    MyClass obj;  // Constructeur appelé
    // ...
}  // Destructeur appelé automatiquement (fin de portée)

MyClass *ptr = new MyClass();  // Constructeur appelé
// ...
delete ptr;  // Destructeur appelé explicitement
```

---

## 5. Le pointeur this

### Concept
- `this` est un pointeur vers l'objet courant
- Disponible automatiquement dans toutes les méthodes non-static
- Type : `ClassName* const` (pointeur constant vers l'objet)

### Utilisation
```cpp
class Person {
    string name;
    int age;

public:
    void setName(string name) {
        this->name = name;  // Distinguer attribut et paramètre
    }

    void setAge(int age) {
        this->age = age;
    }

    Person& setNameAndAge(string name, int age) {
        this->name = name;
        this->age = age;
        return *this;  // Retourner l'objet lui-même
    }

    void display() {
        cout << "Adresse de l'objet : " << this << endl;
        cout << "name: " << this->name << endl;  // Équivalent à : name
        cout << "age: " << age << endl;          // this-> implicite
    }
};
```

**Chaînage de méthodes (method chaining) :**
```cpp
Person p;
p.setNameAndAge("Alice", 25).display();  // Possible car setNameAndAge retourne *this
```

---

## 6. Attributs et méthodes de classe (static)

### Attribut de classe
Un attribut partagé par TOUTES les instances

```cpp
// .hpp
class BankAccount {
    static int accountsCounter;  // Attribut de classe
    int accountNumber;           // Attribut d'instance

public:
    BankAccount();
    static int getAccountsCounter();  // Méthode de classe
};

// .cpp
int BankAccount::accountsCounter = 0;  // INITIALISATION OBLIGATOIRE

BankAccount::BankAccount() {
    accountsCounter++;           // Incrémenter le compteur
    accountNumber = accountsCounter;
}

int BankAccount::getAccountsCounter() {
    return accountsCounter;
}
```

**Utilisation :**
```cpp
BankAccount acc1;
BankAccount acc2;
BankAccount acc3;

cout << BankAccount::getAccountsCounter();  // 3

// Si public (déconseillé)
cout << BankAccount::accountsCounter;  // 3
```

**Caractéristiques :**
- Déclaré avec `static`
- Partagé par toutes les instances
- Existe même sans instance
- DOIT être initialisé dans le .cpp (en dehors de la classe)
- Accès avec `ClassName::attribut` ou `ClassName::method()`

### Méthode de classe
```cpp
class MathUtils {
    static double pi;

public:
    static double getPi() {  // Méthode de classe
        return pi;
    }

    static double square(double x) {
        return x * x;
    }

    // Méthode de classe : PAS d'accès aux attributs d'instance !
    static void info() {
        // cout << this->name;  // ERREUR : pas de 'this' dans static !
        cout << "Class MathUtils" << endl;
    }
};

double MathUtils::pi = 3.14159;

// Utilisation
double p = MathUtils::getPi();      // Pas besoin d'objet
double sq = MathUtils::square(5);   // 25
```

**Restrictions :**
- Pas d'accès à `this`
- Pas d'accès aux attributs/méthodes d'instance
- Peut accéder uniquement aux membres static

---

## 7. Méthodes const

### Syntaxe
```cpp
class Person {
    string name;
    int age;

public:
    // Méthode const : ne modifie PAS les attributs
    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    void display() const {
        cout << name << ", " << age << endl;
        // name = "Test";  // ERREUR : modification interdite
    }

    // Méthode non-const : peut modifier les attributs
    void setName(string n) {
        name = n;
    }
};
```

**Avantages :**
- Garantit qu'une méthode ne modifie pas l'objet
- Permet d'appeler la méthode sur des objets const
- Documenté dans la signature

```cpp
void printPerson(const Person &p) {
    p.display();    // OK : display() est const
    // p.setName("Test");  // ERREUR : setName() n'est pas const
}
```

---

## 8. Tableaux d'objets

### Tableaux statiques
```cpp
// Utilise le constructeur par défaut pour tous
Person people[3];

// Initialisation individuelle
Person people[3] = {
    Person("Alice", 25),
    Person("Bob", 30),
    Person("Charlie", 35)
};

// Accès
people[0].display();
people[1].setAge(31);
```

### Tableaux dynamiques
```cpp
// Allouer (utilise le constructeur par défaut)
Person *people = new Person[5];

// Utiliser
people[0].setName("Alice");
people[1].setName("Bob");

// Accès
people[0].display();

// Libérer
delete[] people;  // Appelle le destructeur pour chaque élément
```

**IMPORTANT :**
- Un tableau dynamique d'objets nécessite un constructeur par défaut
- Impossible d'utiliser un constructeur avec paramètres lors de l'allocation
- Solution : utiliser un tableau de pointeurs

### Tableaux de pointeurs vers objets
```cpp
// Allouer le tableau de pointeurs
Person **people = new Person*[3];

// Créer chaque objet individuellement
people[0] = new Person("Alice", 25);
people[1] = new Person("Bob", 30);
people[2] = new Person("Charlie", 35);

// Accès avec ->
people[0]->display();
people[1]->setAge(31);

// Libérer
for (int i = 0; i < 3; i++) {
    delete people[i];  // Détruire chaque objet
}
delete[] people;       // Détruire le tableau de pointeurs
```

---

## 9. Accès aux membres

### Avec un objet
```cpp
Person p("Alice", 25);

p.display();           // Appeler une méthode
string n = p.getName(); // Getter
p.setAge(26);          // Setter
```

### Avec un pointeur
```cpp
Person *ptr = new Person("Bob", 30);

ptr->display();         // Opérateur ->
string n = ptr->getName();
ptr->setAge(31);

// Équivalent (mais moins lisible)
(*ptr).display();
(*ptr).setAge(32);

delete ptr;
```

**Règle simple :**
- `.` pour les objets
- `->` pour les pointeurs

---

## 10. Fonctions amies (friend)

### Concept
Une fonction ou classe déclarée `friend` a accès aux membres privés

```cpp
class BankAccount {
private:
    double balance;

public:
    BankAccount(double b) : balance(b) { }

    // Fonction amie : accès aux membres privés
    friend void displayBalance(const BankAccount &account);

    // Classe amie
    friend class Auditor;
};

// Définition de la fonction amie (HORS de la classe)
void displayBalance(const BankAccount &account) {
    cout << "Balance: " << account.balance << endl;  // OK : friend
}

class Auditor {
public:
    void audit(const BankAccount &account) {
        cout << "Auditing balance: " << account.balance << endl;  // OK : friend
    }
};
```

**Quand utiliser ?**
- Rarement ! (violation de l'encapsulation)
- Opérateurs surchargés (<<, >>, etc.)
- Fonctions nécessitant un accès symétrique à plusieurs classes

---

# CHAPITRE 3 : Pointeurs et Références avec Objets

## 1. Constructeur de copie

### Problème
```cpp
class Test {
    int *ptr;
public:
    Test(int value) {
        ptr = new int(value);
    }

    ~Test() {
        delete ptr;
    }
};

Test a(5);
Test b = a;  // Constructeur de copie par défaut (shallow copy)
             // a.ptr et b.ptr pointent vers la MÊME adresse !
```

**Shallow copy (copie superficielle) :**
```
a.ptr → [5]
         ↑
b.ptr ───┘
```

Quand `b` est détruit, `ptr` est libéré.
Quand `a` est détruit, `ptr` est libéré à nouveau → **CRASH !**

### Solution : Constructeur de copie personnalisé

```cpp
class Test {
    int *ptr;

public:
    // Constructeur normal
    Test(int value) {
        ptr = new int(value);
    }

    // Constructeur de copie
    Test(const Test &other) {
        // Copier la VALEUR pointée, pas l'adresse
        ptr = new int(*other.ptr);  // Deep copy
    }

    // Destructeur
    ~Test() {
        delete ptr;
    }
};
```

**Deep copy (copie profonde) :**
```
a.ptr → [5]

b.ptr → [5]  (nouvelle allocation)
```

### Signature
```cpp
ClassName(const ClassName &other);
```

**Points importants :**
- Paramètre passé par référence (sinon récursion infinie)
- Paramètre `const` (on ne modifie pas l'original)
- Copie profonde des pointeurs

### Quand est-il appelé ?
```cpp
Test a(5);

// 1. Initialisation par copie
Test b = a;       // Constructeur de copie
Test c(a);        // Constructeur de copie

// 2. Passage par valeur
void func(Test obj) { }  // Constructeur de copie
func(a);

// 3. Retour par valeur
Test createTest() {
    Test t(10);
    return t;  // Constructeur de copie (parfois optimisé)
}
```

---

## 2. Opérateur d'affectation

### Différence avec le constructeur de copie
```cpp
Test a(5);

Test b = a;    // Constructeur de copie (b n'existe pas encore)
Test c(10);
c = a;         // Opérateur d'affectation (c existe déjà)
```

### Problème
```cpp
Test a(5);
Test b(10);
b = a;  // Opérateur d'affectation par défaut (shallow copy)
        // b.ptr pointe maintenant vers la même adresse que a.ptr
        // L'ancienne mémoire de b (10) est perdue (memory leak)
```

### Solution : Opérateur d'affectation personnalisé

```cpp
class Test {
    int *ptr;

public:
    Test(int value) {
        ptr = new int(value);
    }

    // Opérateur d'affectation
    Test& operator=(const Test &other) {
        // 1. Vérifier l'auto-affectation
        if (this != &other) {
            // 2. Libérer l'ancienne mémoire
            delete ptr;

            // 3. Copier les nouvelles données
            ptr = new int(*other.ptr);
        }

        // 4. Retourner *this pour permettre le chaînage
        return *this;
    }

    ~Test() {
        delete ptr;
    }
};
```

### Signature
```cpp
ClassName& operator=(const ClassName &other);
```

**Étapes cruciales :**
1. **Vérifier l'auto-affectation** : `if (this != &other)`
2. **Libérer l'ancienne mémoire** : `delete ptr;`
3. **Copier les nouvelles données** : copie profonde
4. **Retourner `*this`** : permet `a = b = c;`

### Pourquoi retourner `*this` ?
```cpp
Test a(5), b(10), c(15);

a = b = c;  // Évalué comme : a = (b = c)
            // b = c retourne b, puis a = b

// Équivalent à :
b.operator=(c);  // Retourne b
a.operator=(b);  // Utilise le retour
```

### Auto-affectation
```cpp
Test a(5);
a = a;  // Auto-affectation

// Sans la vérification :
delete ptr;              // ptr libéré
ptr = new int(*other.ptr);  // *other.ptr est invalide (déjà libéré) !
```

---

## 3. Orthodox Canonical Class Form (OCCF)

### Définition
Une classe qui manipule de la mémoire dynamique (pointeurs) DOIT être en OCCF :

1. **Constructeur par défaut**
2. **Constructeur de copie**
3. **Opérateur d'affectation**
4. **Destructeur**

### Template complet
```cpp
// .hpp
class MyClass {
private:
    int *data;
    int size;

public:
    // 1. Constructeur par défaut
    MyClass();

    // 2. Constructeur de copie
    MyClass(const MyClass &other);

    // 3. Opérateur d'affectation
    MyClass& operator=(const MyClass &other);

    // 4. Destructeur
    ~MyClass();

    // Autres constructeurs/méthodes
    MyClass(int s);
    void display() const;
};

// .cpp
#include "MyClass.hpp"
#include <iostream>

using namespace std;

// 1. Constructeur par défaut
MyClass::MyClass() : data(nullptr), size(0) {
    cout << "Default constructor" << endl;
}

// Constructeur avec paramètres
MyClass::MyClass(int s) : size(s) {
    data = new int[size];
    for (int i = 0; i < size; i++) {
        data[i] = 0;
    }
    cout << "Parametric constructor" << endl;
}

// 2. Constructeur de copie
MyClass::MyClass(const MyClass &other) : size(other.size) {
    data = new int[size];
    for (int i = 0; i < size; i++) {
        data[i] = other.data[i];
    }
    cout << "Copy constructor" << endl;
}

// 3. Opérateur d'affectation
MyClass& MyClass::operator=(const MyClass &other) {
    cout << "Assignment operator" << endl;

    // Vérifier l'auto-affectation
    if (this != &other) {
        // Libérer l'ancienne mémoire
        delete[] data;

        // Copier les nouvelles données
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    return *this;
}

// 4. Destructeur
MyClass::~MyClass() {
    delete[] data;
    cout << "Destructor" << endl;
}

void MyClass::display() const {
    for (int i = 0; i < size; i++) {
        cout << data[i] << " ";
    }
    cout << endl;
}
```

### Utilisation
```cpp
int main() {
    MyClass a(5);       // Parametric constructor
    MyClass b = a;      // Copy constructor
    MyClass c;          // Default constructor
    c = a;              // Assignment operator

    return 0;
}  // 3 destructors called (a, b, c)
```

---

## 4. Relations entre classes

### Composition (relation forte)

**Concept :** "A un" (has-a) - Le composite POSSÈDE et GÈRE le composant

**Caractéristiques :**
- Le composant n'existe pas sans le composite
- Le composite crée et détruit le composant
- Attribut de type objet (pas pointeur)

```cpp
// Brain.hpp
class Brain {
    int iq;
public:
    Brain(int iq = 100);
    void think();
};

// Student.hpp
#include "Brain.hpp"

class Student {
    string name;
    Brain brain;  // COMPOSITION : objet directement (pas de pointeur)

public:
    Student(string n, int iq);
    void study();
};

// Student.cpp
Student::Student(string n, int iq) : name(n), brain(iq) {
    // brain est créé automatiquement
}

// Pas besoin de destructeur : brain est détruit automatiquement
```

**Diagramme UML :**
```
Student ◆──── Brain
(losange plein = composition)
```

**Cycle de vie :**
```cpp
{
    Student s("Alice", 120);  // Brain créé automatiquement
    // ...
}  // s détruit → brain détruit automatiquement
```

### Agrégation (relation faible)

**Concept :** "Utilise un" (uses-a) - L'agrégat RÉFÉRENCE le composant

**Caractéristiques :**
- Le composant existe indépendamment
- L'agrégat ne crée ni ne détruit le composant
- Attribut de type pointeur

```cpp
// File.hpp
class File {
    string filename;
    string content;
public:
    File(string name);
    string getContent() const;
};

// Email.hpp
class Email {
    string subject;
    File *attachment;  // AGRÉGATION : pointeur (référence externe)

public:
    Email(string subj, File *file);
    ~Email();  // Ne détruit PAS attachment
    void send();
};

// Email.cpp
Email::Email(string subj, File *file) : subject(subj), attachment(file) {
    // attachment existe déjà, on stocke juste sa référence
}

Email::~Email() {
    // NE PAS delete attachment !
    // attachment existe indépendamment de l'email
}
```

**Diagramme UML :**
```
Email ◇──── File
(losange vide = agrégation)
```

**Cycle de vie :**
```cpp
File f("document.pdf");     // File créé indépendamment

{
    Email e("Hello", &f);   // Email référence le File
    e.send();
}  // e détruit, mais f existe toujours !

// Utiliser f ailleurs
```

### Comparaison Composition vs Agrégation

| Critère | Composition | Agrégation |
|---------|-------------|------------|
| **Lien** | Fort | Faible |
| **Existence** | Dépendante | Indépendante |
| **Création** | Par le composite | Externe |
| **Destruction** | Par le composite | Externe |
| **Implémentation** | Objet membre | Pointeur membre |
| **UML** | ◆ (losange plein) | ◇ (losange vide) |

### Exemples concrets

**Composition :**
- Voiture ◆──── Moteur (pas de moteur sans voiture)
- Maison ◆──── Pièce
- Livre ◆──── Page
- Personne ◆──── Cœur

**Agrégation :**
- Cours ◇──── Étudiant (étudiant existe hors du cours)
- Équipe ◇──── Joueur
- Playlist ◇──── Chanson
- Email ◇──── Fichier joint

### Multiplicité

**Un à plusieurs (agrégation) :**
```cpp
class Course {
    string name;
    Student **students;  // Tableau de pointeurs
    int nbStudents;

public:
    Course(string n, int maxStudents) : name(n), nbStudents(0) {
        students = new Student*[maxStudents];
    }

    void addStudent(Student *s) {
        students[nbStudents++] = s;
    }

    ~Course() {
        delete[] students;  // Détruit le tableau, pas les étudiants !
    }
};
```

**Un à plusieurs (composition) :**
```cpp
class Car {
    Wheel wheels[4];  // Tableau d'objets (composition)

public:
    Car() {
        // wheels créés automatiquement
    }
    // wheels détruits automatiquement
};
```

---

# CHECKLIST DE RÉVISION

## Chapitre 1 : Transition C → C++

- [ ] Je connais les opérateurs `<<` et `>>` avec `cout` et `cin`
- [ ] Je sais utiliser `getline()` pour lire une ligne complète
- [ ] Je connais le type `bool` et ses valeurs `true`/`false`
- [ ] Je sais déclarer une variable n'importe où dans le code
- [ ] Je comprends la durée de vie d'une variable (portée de bloc)
- [ ] Je sais déclarer et utiliser une référence avec `&`
- [ ] Je connais la différence entre référence et pointeur
- [ ] Je sais utiliser `new` et `delete` pour la mémoire dynamique
- [ ] Je sais allouer et libérer un tableau avec `new[]` et `delete[]`
- [ ] Je sais créer un tableau 2D dynamique
- [ ] Je sais utiliser la classe `string` et ses opérations (+, ==, length, [])
- [ ] Je sais définir des arguments par défaut dans une fonction
- [ ] Je comprends la surcharge de fonctions
- [ ] Je sais passer des arguments par valeur, pointeur, référence et référence constante
- [ ] Je sais quand utiliser chaque type de passage

## Chapitre 2 : Déclaration de Classes et Objets

- [ ] Je sais déclarer une classe avec attributs privés et méthodes publiques
- [ ] Je comprends le principe d'encapsulation
- [ ] Je sais séparer une classe en .hpp et .cpp
- [ ] Je sais écrire des include guards (#ifndef, #define, #endif)
- [ ] Je connais l'opérateur de résolution de portée `::`
- [ ] Je sais implémenter un constructeur par défaut
- [ ] Je sais implémenter un constructeur avec paramètres
- [ ] Je connais la liste d'initialisation et ses avantages
- [ ] Je sais surcharger des constructeurs
- [ ] Je comprends le rôle du destructeur
- [ ] Je sais quand créer un destructeur personnalisé
- [ ] Je connais le pointeur `this` et son utilisation
- [ ] Je sais créer des attributs de classe avec `static`
- [ ] Je sais initialiser un attribut static dans le .cpp
- [ ] Je sais créer des méthodes de classe avec `static`
- [ ] Je comprends les restrictions des méthodes static
- [ ] Je sais déclarer une méthode `const`
- [ ] Je sais créer et utiliser des tableaux d'objets
- [ ] Je sais créer des tableaux dynamiques d'objets
- [ ] Je connais l'opérateur `.` pour les objets et `->` pour les pointeurs
- [ ] Je comprends le concept de fonction amie (`friend`)

## Chapitre 3 : Pointeurs et Références avec Objets

- [ ] Je comprends le problème de la shallow copy
- [ ] Je sais implémenter un constructeur de copie
- [ ] Je sais quand le constructeur de copie est appelé
- [ ] Je comprends la différence entre constructeur de copie et opérateur d'affectation
- [ ] Je sais implémenter l'opérateur d'affectation
- [ ] Je sais gérer l'auto-affectation
- [ ] Je comprends pourquoi retourner `*this`
- [ ] Je connais les 4 éléments de l'OCCF
- [ ] Je sais mettre une classe en OCCF
- [ ] Je comprends la différence entre composition et agrégation
- [ ] Je sais implémenter une relation de composition (objet membre)
- [ ] Je sais implémenter une relation d'agrégation (pointeur membre)
- [ ] Je sais quand utiliser composition vs agrégation
- [ ] Je sais gérer la destruction dans chaque cas

## Concepts transversaux

- [ ] Je comprends la différence entre déclaration (.hpp) et implémentation (.cpp)
- [ ] Je sais quand utiliser `using namespace std;` (cpp seulement, jamais en hpp)
- [ ] Je comprends les fuites mémoire et comment les éviter
- [ ] Je sais utiliser le principe RAII (Resource Acquisition Is Initialization)
- [ ] Je comprends l'importance de respecter new/delete et new[]/delete[]

---

# ERREURS FRÉQUENTES À ÉVITER

## Gestion mémoire
```cpp
// ❌ MAUVAIS
int *ptr = new int[10];
delete ptr;  // Devrait être delete[]

int *ptr = new int;
delete[] ptr;  // Devrait être delete

// ✅ BON
int *ptr = new int[10];
delete[] ptr;

int *ptr = new int;
delete ptr;
```

## Constructeur de copie
```cpp
// ❌ MAUVAIS : shallow copy
MyClass::MyClass(const MyClass &other) {
    ptr = other.ptr;  // Les deux pointent au même endroit !
}

// ✅ BON : deep copy
MyClass::MyClass(const MyClass &other) {
    ptr = new int(*other.ptr);
}
```

## Opérateur d'affectation
```cpp
// ❌ MAUVAIS : pas de vérification, pas de libération
MyClass& MyClass::operator=(const MyClass &other) {
    ptr = new int(*other.ptr);  // Memory leak !
    return *this;
}

// ✅ BON
MyClass& MyClass::operator=(const MyClass &other) {
    if (this != &other) {
        delete ptr;
        ptr = new int(*other.ptr);
    }
    return *this;
}
```

## Static
```cpp
// ❌ MAUVAIS : static non initialisé
// .hpp
class MyClass {
    static int counter;
};
// .cpp : RIEN (oubli)

// ✅ BON
// .cpp
int MyClass::counter = 0;
```

## Headers
```cpp
// ❌ MAUVAIS : using dans .hpp
// MyClass.hpp
using namespace std;  // Pollue tous les fichiers qui incluent !

// ✅ BON : using dans .cpp uniquement
// MyClass.hpp
class MyClass {
    std::string name;
};

// MyClass.cpp
using namespace std;
```

## Composition/Agrégation
```cpp
// ❌ MAUVAIS : détruire un objet agrégé
class Email {
    File *attachment;
public:
    ~Email() {
        delete attachment;  // Erreur : pas notre responsabilité !
    }
};

// ✅ BON
class Email {
    File *attachment;
public:
    ~Email() {
        // Ne rien faire, attachment existe indépendamment
    }
};
```

---

# ASTUCES ET BONNES PRATIQUES

## Conventions de nommage
```cpp
class ClassName {          // PascalCase pour les classes
private:
    int attributeName;     // camelCase pour les attributs

public:
    void methodName();     // camelCase pour les méthodes
    void getAttributeName() const;
    void setAttributeName(int value);
};
```

## Const correctness
```cpp
// Toujours const ce qui doit l'être
class Person {
    string name;

public:
    // Getter : const
    string getName() const { return name; }

    // Setter : pas const
    void setName(string n) { name = n; }

    // Display : const
    void display() const {
        cout << name << endl;
    }
};

// Paramètres : const ref pour les objets en lecture seule
void printPerson(const Person &p) {  // Pas de copie + protection
    p.display();
}
```

## Liste d'initialisation
```cpp
// Toujours préférer la liste d'initialisation
// ✅ BON
MyClass::MyClass(int a, string b) : attr1(a), attr2(b) {
}

// ❌ MOINS BON (mais pas faux)
MyClass::MyClass(int a, string b) {
    attr1 = a;
    attr2 = b;
}
```

## Include guards
```cpp
// Toujours dans les .hpp
#ifndef MYCLASS_HPP
#define MYCLASS_HPP

class MyClass {
    // ...
};

#endif
```

## Ordre de déclaration
```cpp
class MyClass {
private:      // Toujours en premier
    // Attributs

public:       // Ensuite
    // Constructeurs
    // Destructeur
    // Méthodes publiques

private:      // Enfin (optionnel)
    // Méthodes privées helper
};
```

---

**FIN DU RÉSUMÉ**

**Bonne révision ! 🚀**