# Chapitre 5 : Héritage (Inheritance)

## Table des matières
1. [Implémenter la relation d'héritage](#1-implémenter-la-relation-dhéritage)
2. [Constructeurs, Destructeurs et Assignation](#2-constructeurs-destructeurs-et-assignation)
3. [Redéfinition de membres](#3-redéfinition-de-membres)
4. [Héritage multiple](#4-héritage-multiple)

---

## Objectifs du chapitre

✓ Implémenter en C++ la relation d'héritage et comprendre précisément comment les membres d'une classe sont transmis à une classe héritante

✓ Savoir redéfinir une méthode dans plusieurs classes de la même hiérarchie

✓ Gérer les problèmes liés à l'héritage multiple

---

## 1. Implémenter la relation d'héritage

### 1.1 Rappels fondamentaux

**Définition** : L'héritage est une relation de spécialisation/généralisation entre deux classes.

- Une **classe enfant** (child class) spécialise une **classe parent** (parent class)
- La classe enfant hérite des attributs et méthodes de la classe parent
- La classe enfant peut définir ses propres membres en plus de ceux hérités

**Visibilité protected** : En plus de `public` et `private`, on dispose de `protected` :
- Membres accessibles dans la classe et ses descendants
- Non accessibles depuis l'extérieur

---

### 1.2 Déclaration d'une classe enfant

**Syntaxe** :
```cpp
class Child : visibility Parent
{
private:
    // Membres privés

protected:
    // Membres protégés

public:
    // Membres publics
};
```

**Points clés** :
- La classe parent doit être déclarée avant
- Les nouveaux membres (non hérités) sont déclarés dans la classe enfant
- La `visibility` définit le statut des membres hérités dans la classe enfant
- Elle peut être : `public`, `protected` ou `private`

---

### 1.3 Tableau de visibilité des membres hérités

| Type d'héritage | Visibilité dans Parent | Visibilité dans Child |
|-----------------|------------------------|----------------------|
| **public**      | public                 | public               |
|                 | protected              | protected            |
|                 | private                | private (inaccessible) |
| **protected**   | public                 | protected            |
|                 | protected              | protected            |
|                 | private                | private (inaccessible) |
| **private**     | public                 | private (accessible) |
|                 | protected              | private (accessible) |
|                 | private                | private (inaccessible) |

**Important** : Les membres `private` du parent ne sont jamais accessibles dans l'enfant !

---

### 1.4 Exemples de visibilité

#### Héritage public d'un attribut public

```cpp
class Parent
{
public:
    double balance;
};

class Child : public Parent
{
public:
    void display(void) {
        cout << "$" << balance << endl;  // OK : balance reste public
    }
};

int main()
{
    Parent parent;
    parent.balance = 100000;  // OK
    Child child;
    child.balance = 34;       // OK
    return 0;
}
```

#### Héritage public d'un attribut protected

```cpp
class Parent
{
protected:
    double balance;
};

class Child : public Parent
{
public:
    void display(void) {
        cout << "$" << balance << endl;  // OK dans la classe
    }
};

int main()
{
    Parent parent;
    parent.balance = 100000;  // ERREUR : protected
    Child child;
    child.balance = 34;       // ERREUR : protected
    return 0;
}
```

#### Héritage public d'un attribut private

```cpp
class Parent
{
private:
    double balance;
};

class Child : public Parent
{
public:
    void display(void) {
        cout << "$" << balance << endl;  // ERREUR : inaccessible
    }
};
```

#### Héritage protected d'un attribut public

```cpp
class Parent
{
public:
    double balance;
};

class Child : protected Parent
{
public:
    void display(void) {
        cout << "$" << balance << endl;  // OK dans la classe
    }
};

int main()
{
    Parent parent;
    parent.balance = 100000;  // OK pour Parent
    Child child;
    child.balance = 34;       // ERREUR : devient protected dans Child
    return 0;
}
```

---

### 1.5 Conversion d'objets

**Règles de conversion** :

✓ Un objet d'une classe enfant **peut être converti** en objet de la classe parent (héritage public)
- Perte des membres spécifiques de la classe enfant

✗ Un objet d'une classe parent **ne peut pas être converti** en objet de la classe enfant
- Membres non définis

**Exemple** :
```cpp
class Parent
{
protected:
    double balance;
};

class Child : public Parent
{
private:
    bool allowed;
public:
    void display(void) {
        cout << "$" << balance << endl;
    }
};

int main()
{
    Parent parent;
    Child child;

    parent = child;  // OK : conversion Child → Parent (perte de allowed)
    child = parent;  // ERREUR : conversion Parent → Child impossible

    return 0;
}
```

---

### 1.6 Conversion de pointeurs et références

**Même règle** : Un pointeur (ou référence) vers un objet enfant peut être converti en pointeur (ou référence) vers un objet parent.

```cpp
int main()
{
    Parent parent;
    Child child;
    child.balance = 36;
    child.allowed = true;

    Parent *p = &parent;
    Child *c = &child;

    p = c;  // OK : pointeur Child → Parent (perte de allowed)
    cout << p->balance << endl;  // Affiche 36

    return 0;
}
```

**Important** : La conversion s'accompagne d'une perte des membres spécialisés de la classe enfant.

---

## 2. Constructeurs, Destructeurs et Assignation

### 2.1 Constructeurs

**Principe fondamental** : Les constructeurs ne sont **pas hérités**.

Lors de l'instanciation d'un objet d'une classe enfant, il faut initialiser :
- Les attributs hérités de la classe parent
- Les nouveaux attributs de la classe enfant

**Solution** : Appel explicite du constructeur du parent dans la liste d'initialisation.

---

### 2.2 Exemple avec Rectangle et Box

**Classe Rectangle** :
```cpp
class Rectangle
{
protected:
    double length, width;

public:
    Rectangle(double x = 0, double y = 0) {
        length = x;
        width = y;
    }

    double area(void) {
        return length * width;
    }
};
```

**Classe Box** :
```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    // Appel du constructeur de Rectangle dans la liste d'initialisation
    Box(double x = 0, double y = 0, double z = 0) : Rectangle(x, y) {
        height = z;
    }

    double volume(void) {
        return length * width * height;
    }
};
```

**Utilisation** :
```cpp
int main()
{
    Box box(2, 4, 5);
    cout << "Volume: " << box.volume() << endl;    // 40

    Rectangle rectangle = box;
    cout << "Area: " << rectangle.area() << endl;  // 8

    return 0;
}
```

---

### 2.3 Appel automatique du constructeur par défaut

Si le parent a un constructeur par défaut, l'appel explicite n'est pas nécessaire (mais recommandé).

```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    Box(double x, double y, double z) : Rectangle(x, y) {
        height = z;
    }

    Box() : height(0) { }  // Appel implicite de Rectangle()
};
```

**Important** : Le constructeur du parent est appelé **avant** celui de l'enfant.

---

### 2.4 Destructeurs

**Principe** : Les destructeurs ne sont **pas hérités**.

- Si nécessaire (attributs dynamiques), définir un destructeur dans la classe enfant
- Le destructeur de l'enfant appelle **implicitement** le destructeur du parent
- Ordre d'appel : destructeur enfant → destructeur parent (inverse de la construction)

```cpp
class Parent
{
public:
    ~Parent() {
        cout << "Destruction Parent" << endl;
    }
};

class Child : public Parent
{
public:
    ~Child() {
        cout << "Destruction Child" << endl;
    }
};

int main()
{
    Child c;
    // Affiche à la fin :
    // Destruction Child
    // Destruction Parent
    return 0;
}
```

---

### 2.5 Opérateur d'assignation

**Cas 1 : Sans redéfinition**
- Le compilateur génère un opérateur d'assignation
- Il appelle automatiquement l'opérateur du parent
- Suffisant si pas d'attributs dynamiques dans l'enfant

**Cas 2 : Avec redéfinition**
- Si on redéfinit `operator=` dans l'enfant
- Il **n'appelle pas automatiquement** celui du parent
- Il faut copier manuellement les attributs hérités

---

### 2.6 Exemple d'opérateur d'assignation

**Rectangle** :
```cpp
class Rectangle
{
protected:
    double length, width;

public:
    Rectangle& operator=(const Rectangle &r) {
        length = r.length;
        width = r.width;
        return *this;
    }
};
```

**Box (mauvaise version)** :
```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    Box& operator=(const Box &b) {
        height = b.height;  // Manque la copie de length et width !
        return *this;
    }
};
```

**Box (bonne version)** :
```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    Box& operator=(const Box &b) {
        Rectangle::operator=(b);  // Appel explicite du parent
        height = b.height;
        return *this;
    }
};
```

**Important** : Le préfixe `Rectangle::` est nécessaire pour éviter une récursion infinie.

---

## 3. Redéfinition de membres

### 3.1 Membres cachés (Hidden members)

**Principe** : Une classe parent et une classe enfant peuvent avoir des membres avec le même nom.

- **Pour les attributs** : peu courant et peu utile
- **Pour les méthodes** : très courant, permet d'adapter le comportement

**Ce n'est PAS une surcharge** (overloading) :
- Surcharge = plusieurs versions dans la **même classe**
- Redéfinition = versions dans des **classes différentes** de la hiérarchie

**C'est un masquage (hiding)** :
- Un objet de la classe enfant voit la méthode de sa classe
- Elle **masque** celle du parent

---

### 3.2 Exemple : Redéfinition de la méthode area()

**Rectangle** :
```cpp
class Rectangle
{
protected:
    double length, width;

public:
    double area(void) {
        return length * width;
    }
};
```

**Box** :
```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    // Redéfinition : calcul de la surface totale d'une boîte
    double area(void) {
        return (2 * length * width) + (2 * height * width) + (2 * length * height);
    }
};
```

**Utilisation** :
```cpp
int main()
{
    Box box(2, 3, 4);
    cout << "Box area: " << box.area() << endl;              // 52 (méthode de Box)
    cout << "Box base area: " << box.Rectangle::area() << endl;  // 6 (méthode de Rectangle)

    return 0;
}
```

---

### 3.3 Opérateur de résolution de portée (::)

**Syntaxe** : `ParentClassName::methodName()`

Permet de forcer l'utilisation de la méthode du parent même depuis un objet enfant.

```cpp
box.area();              // Appelle Box::area()
box.Rectangle::area();   // Appelle Rectangle::area()
```

---

### 3.4 Réutilisation de la méthode parent

On peut utiliser la méthode du parent pour implémenter celle de l'enfant :

```cpp
class Box : public Rectangle
{
protected:
    double height;

public:
    double area(void) {
        if (height == 0) {
            return Rectangle::area();  // Cas dégénéré : rectangle plat
        } else {
            return (2 * length * width) + (2 * height * width) + (2 * length * height);
        }
    }
};
```

---

### 3.5 Héritage successif

Dans une chaîne d'héritage A → B → C → D :
- Si une méthode n'est pas redéfinie à tous les niveaux
- Un objet de D utilisera la première version rencontrée en remontant la hiérarchie

**Exemple** :
```cpp
class A {
    void f() { cout << "A"; }
};

class B : public A { };  // Pas de redéfinition

class C : public B {
    void f() { cout << "C"; }  // Redéfinition
};

class D : public C { };  // Pas de redéfinition

int main() {
    D d;
    d.f();  // Affiche "C" (première version en remontant : C)
}
```

---

## 4. Héritage multiple

### 4.1 Principe

**Définition** : Une classe peut hériter de **plusieurs** classes parents.

```cpp
class Child : visibility Parent1, visibility Parent2, visibility Parent3, ...
{
    // Membres
};
```

**Caractéristiques** :
- La classe enfant hérite de tous les attributs et méthodes de tous les parents
- Peut définir ses propres membres supplémentaires
- Initialisation par appel des constructeurs de tous les parents

---

### 4.2 Exemple : Herbivore, Carnivore, Omnivore

**Diagramme** :
```
    Herbivore        Carnivore
         \              /
          \            /
           \          /
            Omnivore
```

**Herbivore** :
```cpp
class Herbivore
{
protected:
    double grassWeight;

public:
    Herbivore(double x = 0) : grassWeight(x) { }

    void display(void) {
        cout << "I eat " << grassWeight << " kg of grass a day!" << endl;
    }
};
```

**Carnivore** :
```cpp
class Carnivore
{
protected:
    double meatWeight;

public:
    Carnivore(double x = 0) : meatWeight(x) { }

    void display(void) {
        cout << "I eat " << meatWeight << " kg of meat a day!" << endl;
    }
};
```

**Omnivore** :
```cpp
class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;

public:
    Omnivore(double x, double y, bool h) : Carnivore(x), Herbivore(y), human(h) { }

    Omnivore() : human(true) { }

    void display(void) {
        Carnivore::display();
        Herbivore::display();
    }
};
```

**Utilisation** :
```cpp
int main()
{
    Omnivore cat(2, 1, false);
    cat.display();
    // Affiche :
    // I eat 2 kg of meat a day!
    // I eat 1 kg of grass a day!

    return 0;
}
```

---

### 4.3 Problème d'ambiguïté

Si plusieurs parents ont des méthodes avec le même nom → **erreur de compilation**.

```cpp
int main()
{
    Omnivore cat(2, 1, false);
    cat.display();  // ERREUR : Herbivore::display ou Carnivore::display ?

    return 0;
}
```

**Message d'erreur** :
```
error: request for member 'display' is ambiguous
note: candidates are: void Herbivore::display()
note:                 void Carnivore::display()
```

---

### 4.4 Solutions à l'ambiguïté

#### Solution 1 : Opérateur de résolution de portée (::)

```cpp
int main()
{
    Omnivore cat(2, 1, false);
    cat.Carnivore::display();  // Spécifie quelle méthode
    cat.Herbivore::display();
    return 0;
}
```

**Problème** : C'est l'utilisateur qui décide, pas le concepteur (contraire à l'OOP).

---

#### Solution 2 : Directive using

Dans la classe enfant, indiquer quelle méthode utiliser :

```cpp
class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;

public:
    Omnivore(double x, double y, bool h) : Carnivore(x), Herbivore(y), human(h) { }

    using Carnivore::display;  // Utilise la méthode de Carnivore
};

int main()
{
    Omnivore cat(2, 1, false);
    cat.display();  // Appelle Carnivore::display()
    // Affiche : I eat 2 kg of meat a day!

    return 0;
}
```

**Problème** : Force un choix unique.

---

#### Solution 3 : Redéfinition (MEILLEURE)

Redéfinir la méthode dans la classe enfant :

```cpp
class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;

public:
    Omnivore(double x, double y, bool h) : Carnivore(x), Herbivore(y), human(h) { }

    void display(void) {
        Carnivore::display();
        Herbivore::display();
    }
};

int main()
{
    Omnivore cat(2, 1, false);
    cat.display();
    // Affiche :
    // I eat 2 kg of meat a day!
    // I eat 1 kg of grass a day!

    return 0;
}
```

**Avantage** : Le concepteur garde le contrôle du comportement.

---

### 4.5 Problème de duplication d'attributs

**Situation** : Une classe hérite plusieurs fois de la même classe grand-parent.

**Diagramme** :
```
         Animal
         /    \
        /      \
   Herbivore  Carnivore
        \      /
         \    /
        Omnivore
```

**Problème** : Omnivore hérite **deux fois** d'Animal (via Herbivore et Carnivore).
- Duplication des attributs d'Animal
- Ambiguïté lors de l'accès

---

### 4.6 Exemple de duplication

**Animal** :
```cpp
class Animal
{
protected:
    int age;

public:
    Animal(int a = 0) : age(a) { }
};
```

**Herbivore** :
```cpp
class Herbivore : public Animal
{
protected:
    double grassWeight;

public:
    Herbivore(int a = 0, double x = 0) : Animal(a), grassWeight(x) { }
};
```

**Carnivore** :
```cpp
class Carnivore : public Animal
{
protected:
    double meatWeight;

public:
    Carnivore(int a = 0, double x = 0) : Animal(a), meatWeight(x) { }
};
```

**Omnivore** :
```cpp
class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;

public:
    Omnivore(int a, double x, double y, bool h) : Carnivore(a, x), Herbivore(a, y), human(h) { }

    void display(void) {
        Carnivore::display();
        Herbivore::display();
        cout << "I am " << age << " years old!" << endl;  // ERREUR : ambiguïté !
    }
};
```

**Erreur** :
```
error: reference to 'age' is ambiguous
note: candidates are: int Animal::age
note:                 int Animal::age
```

---

### 4.7 Solution partielle (scope operator)

```cpp
void display(void) {
    Carnivore::display();
    Herbivore::display();
    cout << "I am " << Herbivore::age << " years old!" << endl;  // OK mais...
}
```

**Problème** : On conserve **deux copies** de `age` avec tous les risques (modifier l'une sans l'autre).

---

### 4.8 Solution complète : Héritage virtuel

**Principe** : Déclarer l'héritage comme `virtual` pour éviter la duplication.

**Syntaxe** :
```cpp
class Child : visibility virtual Parent
{
    // Membres
};
```

**Application** :
```cpp
class Herbivore : public virtual Animal
{
protected:
    double grassWeight;

public:
    Herbivore(int a = 0, double x = 0) : Animal(a), grassWeight(x) { }
};

class Carnivore : public virtual Animal
{
protected:
    double meatWeight;

public:
    Carnivore(int a = 0, double x = 0) : Animal(a), meatWeight(x) { }
};
```

---

### 4.9 Constructeur avec héritage virtuel

**IMPORTANT** : Avec l'héritage virtuel, **la classe au bas de la hiérarchie** doit initialiser la classe virtuelle.

```cpp
class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;

public:
    // DOIT appeler Animal() directement
    Omnivore(int a, double x, double y, bool h) : Animal(a), Carnivore(a, x), Herbivore(a, y), human(h) { }

    Omnivore() : human(true) { }

    void display(void) {
        Carnivore::display();
        Herbivore::display();
        cout << "I am " << age << " years old!" << endl;  // OK maintenant !
    }
};
```

**Règle** :
- Sans `virtual` : chaque classe initialise ses parents directs
- Avec `virtual` : la classe finale initialise la classe virtuelle (les appels intermédiaires sont ignorés)
- Si pas d'appel explicite, le constructeur par défaut de la classe virtuelle est appelé

---

### 4.10 Exemple complet fonctionnel

```cpp
#include <iostream>
using namespace std;

class Animal
{
protected:
    int age;
public:
    Animal(int a = 0) : age(a) { }
};

class Herbivore : public virtual Animal
{
protected:
    double grassWeight;
public:
    Herbivore(int a = 0, double x = 0) : Animal(a), grassWeight(x) { }
    void display(void) {
        cout << "I eat " << grassWeight << " kg of grass a day!" << endl;
    }
};

class Carnivore : public virtual Animal
{
protected:
    double meatWeight;
public:
    Carnivore(int a = 0, double x = 0) : Animal(a), meatWeight(x) { }
    void display(void) {
        cout << "I eat " << meatWeight << " kg of meat a day!" << endl;
    }
};

class Omnivore : public Carnivore, public Herbivore
{
private:
    bool human;
public:
    Omnivore(int a, double x, double y, bool h)
        : Animal(a), Carnivore(a, x), Herbivore(a, y), human(h) { }

    Omnivore() : human(true) { }

    void display(void) {
        Carnivore::display();
        Herbivore::display();
        cout << "I am " << age << " years old!" << endl;
    }
};

int main()
{
    Omnivore cat(5, 2, 1, false);
    cat.display();
    // Affiche :
    // I eat 2 kg of meat a day!
    // I eat 1 kg of grass a day!
    // I am 5 years old!

    return 0;
}
```

---

## Checklist de révision

### Concepts fondamentaux
- [ ] Je comprends la relation d'héritage (parent/enfant)
- [ ] Je connais les trois niveaux de visibilité (public, protected, private)
- [ ] Je sais utiliser le mot-clé `protected`
- [ ] Je comprends le tableau de visibilité des membres hérités

### Syntaxe
- [ ] Je sais déclarer une classe enfant : `class Child : visibility Parent`
- [ ] Je sais appeler le constructeur parent : `Child() : Parent() { }`
- [ ] Je sais utiliser l'opérateur :: : `object.ParentClass::method()`
- [ ] Je sais déclarer un héritage multiple : `class C : public A, public B`
- [ ] Je sais déclarer un héritage virtuel : `class C : public virtual A`

### Conversions
- [ ] Je sais qu'on peut convertir enfant → parent (avec perte)
- [ ] Je sais qu'on ne peut PAS convertir parent → enfant
- [ ] Cela s'applique aussi aux pointeurs et références

### Constructeurs et destructeurs
- [ ] Je sais que les constructeurs ne sont pas hérités
- [ ] Je sais appeler explicitement le constructeur du parent
- [ ] Je connais l'ordre : constructeur parent → constructeur enfant
- [ ] Je sais que les destructeurs ne sont pas hérités
- [ ] Je connais l'ordre : destructeur enfant → destructeur parent
- [ ] Avec héritage virtuel : la classe finale initialise la classe virtuelle

### Opérateur d'assignation
- [ ] Sans redéfinition : appel automatique de l'opérateur du parent
- [ ] Avec redéfinition : appel manuel nécessaire avec `Parent::operator=()`

### Redéfinition
- [ ] Je comprends la différence entre surcharge et redéfinition (masquage)
- [ ] Je sais redéfinir une méthode dans une classe enfant
- [ ] Je sais appeler la version parent avec `::`
- [ ] Je sais réutiliser la méthode parent dans l'implémentation enfant

### Héritage multiple
- [ ] Je sais déclarer un héritage multiple
- [ ] Je connais les trois solutions au problème d'ambiguïté
- [ ] Je sais qu'il faut privilégier la redéfinition
- [ ] Je comprends le problème de duplication d'attributs
- [ ] Je sais utiliser l'héritage virtuel pour éviter la duplication

---

## Erreurs courantes à éviter

### ❌ Erreur 1 : Oublier d'appeler le constructeur parent
```cpp
class Box : public Rectangle
{
    double height;
public:
    Box(double x, double y, double z) {  // Manque : Rectangle(x, y)
        height = z;
        // length et width ne sont pas initialisés !
    }
};
```

### ✅ Correction :
```cpp
Box(double x, double y, double z) : Rectangle(x, y) {
    height = z;
}
```

---

### ❌ Erreur 2 : Accéder à un membre private du parent
```cpp
class Parent {
private:
    int value;
};

class Child : public Parent {
public:
    void display() {
        cout << value;  // ERREUR : value est private dans Parent
    }
};
```

### ✅ Correction : Utiliser protected
```cpp
class Parent {
protected:  // Au lieu de private
    int value;
};
```

---

### ❌ Erreur 3 : Ne pas appeler l'opérateur= du parent
```cpp
class Box : public Rectangle
{
public:
    Box& operator=(const Box &b) {
        height = b.height;  // Manque la copie de length et width
        return *this;
    }
};
```

### ✅ Correction :
```cpp
Box& operator=(const Box &b) {
    Rectangle::operator=(b);  // Appel du parent
    height = b.height;
    return *this;
}
```

---

### ❌ Erreur 4 : Ambiguïté en héritage multiple
```cpp
class Omnivore : public Carnivore, public Herbivore {
    // Les deux ont display()
};

int main() {
    Omnivore o;
    o.display();  // ERREUR : ambiguïté !
}
```

### ✅ Correction : Redéfinir
```cpp
class Omnivore : public Carnivore, public Herbivore {
public:
    void display() {
        Carnivore::display();
        Herbivore::display();
    }
};
```

---

### ❌ Erreur 5 : Oublier virtual en cas de duplication
```cpp
class Omnivore : public Carnivore, public Herbivore {
    // Herbivore et Carnivore héritent tous deux d'Animal
    // → deux copies d'Animal dans Omnivore !
};
```

### ✅ Correction :
```cpp
class Herbivore : public virtual Animal { };
class Carnivore : public virtual Animal { };

class Omnivore : public Carnivore, public Herbivore {
    Omnivore(int a, ...) : Animal(a), ... { }  // Initialise Animal directement
};
```

---

## Exercices pratiques

### Exercice 1 : Arbre généalogique
Créer :
- Classe parent `Tree` avec : species, age, height
- Classe enfant `Deciduous` avec : leavesColor, loseLeaves (bool)
- Classe enfant `Coniferous` avec : needlesColor, loseNeedles (bool)
- Méthode display() dans chaque classe
- Constructeurs et destructeurs appropriés

---

### Exercice 2 : Formes géométriques
Créer :
- Classe `Shape` avec : color, position
- Classes `Circle`, `Rectangle`, `Triangle` héritant de `Shape`
- Méthode `area()` dans chaque classe
- Méthode `display()` redéfinie

---

### Exercice 3 : Héritage multiple
Créer :
- Classes `FlyingAnimal` et `SwimmingAnimal`
- Classe `Duck` héritant des deux
- Gérer correctement les ambiguïtés
- Implémenter les méthodes appropriées

---

## Points clés à retenir

1. **Héritage** = relation "est-un" (is-a)
2. **protected** = accessible dans la classe et ses descendants
3. **Constructeurs non hérités** → appel explicite nécessaire
4. **Destructeurs non hérités** → appel implicite (ordre inverse)
5. **Redéfinition ≠ Surcharge** (classes différentes vs même classe)
6. **Conversion** : enfant → parent OK, parent → enfant NON
7. **Héritage multiple** → attention aux ambiguïtés
8. **Héritage virtuel** → évite la duplication d'attributs
9. **Avec virtual** → la classe finale initialise la classe virtuelle

---

## Pour aller plus loin

Dans le chapitre suivant (Polymorphisme), nous verrons :
- Les méthodes virtuelles
- Le polymorphisme dynamique
- Les classes abstraites
- Les destructeurs virtuels

Ces concepts s'appuient sur l'héritage pour permettre un comportement adaptatif à l'exécution.
