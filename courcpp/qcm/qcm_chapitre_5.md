# QCM C++ - Chapitre 5 : Héritage (Inheritance)

## Instructions
- **60 questions** au total (15 par partie)
- **4 parties** thématiques pour une progression pédagogique
- **1 seule bonne réponse** par question (sauf indication contraire)
- **Barème** : 1 point par bonne réponse
- **Temps conseillé** : 60 minutes
- **Les réponses sont à la fin du document**

---

# PARTIE 1 : Implémenter la relation d'héritage (15 questions)

## Question 1.1
Quelle est la syntaxe correcte pour déclarer une classe enfant ?
- A) `class Child extends Parent { };`
- B) `class Child : public Parent { };`
- C) `class Child inherit Parent { };`
- D) `class Child -> Parent { };`

## Question 1.2
Quel niveau de visibilité permet l'accès dans la classe ET ses descendants ?
- A) `public`
- B) `private`
- C) `protected`
- D) `internal`

## Question 1.3
Avec un héritage `public`, un membre `protected` du parent devient \_\_\_ dans l'enfant ?
- A) `public`
- B) `protected`
- C) `private`
- D) Inaccessible

## Question 1.4
Un membre `private` de la classe parent est-il accessible dans la classe enfant ?
- A) Oui, toujours
- B) Non, jamais
- C) Oui, seulement avec héritage public
- D) Oui, avec l'opérateur `::`

## Question 1.5
Avec un héritage `protected`, un membre `public` du parent devient \_\_\_ dans l'enfant ?
- A) `public`
- B) `protected`
- C) `private`
- D) Inaccessible

## Question 1.6
Avec un héritage `private`, un membre `public` du parent devient \_\_\_ dans l'enfant ?
- A) `public`
- B) `protected`
- C) `private` (accessible)
- D) `private` (inaccessible)

## Question 1.7
Quelle conversion est VALIDE ?
```cpp
class Parent { };
class Child : public Parent { };
```
- A) `Parent p = Child();` (enfant → parent)
- B) `Child c = Parent();` (parent → enfant)
- C) Les deux
- D) Aucune

## Question 1.8
Que se passe-t-il lors de cette conversion ?
```cpp
Parent p = child;  // child est de type Child
```
- A) Erreur de compilation
- B) Conversion OK, perte des membres spécifiques de Child
- C) Conversion OK, conservation de tous les membres
- D) Comportement indéfini

## Question 1.9
Cette affectation est-elle valide ?
```cpp
Parent *p = new Child();
```
- A) Oui
- B) Non
- C) Oui, seulement si Child hérite en public
- D) Oui, mais dangereux

## Question 1.10
Quel est le type d'héritage par défaut pour une `class` ?
- A) `public`
- B) `private`
- C) `protected`
- D) Aucun (erreur de compilation)

## Question 1.11
Quel est le type d'héritage par défaut pour une `struct` ?
- A) `public`
- B) `private`
- C) `protected`
- D) Aucun

## Question 1.12
Combien de classes parentes peut avoir une classe enfant en C++ ?
- A) 1 uniquement
- B) 2 maximum
- C) Autant qu'on veut (héritage multiple)
- D) Dépend du compilateur

## Question 1.13
Dans cette hiérarchie, quels attributs possède un objet `Box` ?
```cpp
class Rectangle {
protected:
    double length, width;
};

class Box : public Rectangle {
private:
    double height;
};
```
- A) `height` uniquement
- B) `length`, `width`, `height`
- C) `length`, `width` (height est private)
- D) Aucun (tous inaccessibles)

## Question 1.14
Quelle affirmation est VRAIE sur `protected` ?
- A) Accessible depuis n'importe où dans le programme
- B) Accessible uniquement dans la classe
- C) Accessible dans la classe et ses descendants
- D) Équivalent à `private`

## Question 1.15
Peut-on convertir un `Child*` en `Parent*` ?
```cpp
Child *c = new Child();
Parent *p = c;
```
- A) Oui
- B) Non
- C) Seulement avec un cast explicite
- D) Provoque une erreur à l'exécution

---

# PARTIE 2 : Constructeurs, Destructeurs et Assignation (15 questions)

## Question 2.1
Les constructeurs sont-ils hérités ?
- A) Oui
- B) Non
- C) Seulement le constructeur par défaut
- D) Seulement avec `using Parent::Parent;`

## Question 2.2
Comment initialiser les attributs hérités dans le constructeur de l'enfant ?
- A) Directement dans le corps du constructeur
- B) Appeler le constructeur du parent dans la liste d'initialisation
- C) Les laisser non initialisés
- D) Utiliser `this->attribut`

## Question 2.3
Quelle est la syntaxe correcte ?
```cpp
class Box : public Rectangle {
public:
    Box(double x, double y, double z);
};
```
- A) `Box(double x, double y, double z) { Rectangle(x, y); height = z; }`
- B) `Box(double x, double y, double z) : Rectangle(x, y) { height = z; }`
- C) `Box(double x, double y, double z) : height(z) { Rectangle(x, y); }`
- D) `Box(double x, double y, double z) { Rectangle::Rectangle(x, y); }`

## Question 2.4
Dans quel ordre sont appelés les constructeurs ?
```cpp
class Box : public Rectangle { };
Box b;
```
- A) Box puis Rectangle
- B) Rectangle puis Box
- C) En parallèle
- D) Ordre aléatoire

## Question 2.5
Que se passe-t-il si on n'appelle pas explicitement le constructeur du parent ?
- A) Erreur de compilation
- B) Le constructeur par défaut du parent est appelé automatiquement
- C) Les attributs hérités restent non initialisés
- D) Comportement indéfini

## Question 2.6
Les destructeurs sont-ils hérités ?
- A) Oui
- B) Non
- C) Seulement si déclarés `virtual`
- D) Seulement le destructeur par défaut

## Question 2.7
Dans quel ordre sont appelés les destructeurs ?
```cpp
class Box : public Rectangle { };
{
    Box b;
}  // b est détruit ici
```
- A) Rectangle puis Box
- B) Box puis Rectangle
- C) En parallèle
- D) Un seul destructeur appelé

## Question 2.8
Doit-on appeler explicitement le destructeur du parent ?
- A) Oui, toujours
- B) Non, il est appelé automatiquement
- C) Seulement si le parent a des attributs dynamiques
- D) Seulement avec `Parent::~Parent()`

## Question 2.9
Si on ne redéfinit PAS l'opérateur d'affectation dans la classe enfant, que se passe-t-il ?
- A) Erreur de compilation
- B) Le compilateur génère un opérateur qui appelle automatiquement celui du parent
- C) Les attributs hérités ne sont pas copiés
- D) Comportement indéfini

## Question 2.10
Si on redéfinit l'opérateur d'affectation dans la classe enfant, doit-on appeler celui du parent ?
- A) Non, c'est automatique
- B) Oui, manuellement avec `Parent::operator=()`
- C) Seulement si le parent a des pointeurs
- D) Jamais

## Question 2.11
Quelle est la syntaxe correcte pour appeler l'opérateur= du parent ?
```cpp
Box& operator=(const Box &b) {
    // ???
    height = b.height;
    return *this;
}
```
- A) `Rectangle = b;`
- B) `Rectangle::operator=(b);`
- C) `this->Rectangle::operator=(b);`
- D) `Parent::operator=(b);`

## Question 2.12
Combien de constructeurs sont appelés lors de cette ligne ?
```cpp
Box b(2, 3, 4);  // Box hérite de Rectangle
```
- A) 1 (Box)
- B) 2 (Rectangle puis Box)
- C) 0 (aucun)
- D) 3

## Question 2.13
Que se passe-t-il ici ?
```cpp
class Parent {
public:
    Parent(int x) { }  // Pas de constructeur par défaut
};

class Child : public Parent {
public:
    Child() { }  // Manque l'appel à Parent(int)
};
```
- A) OK, le compilateur trouve une solution
- B) Erreur : pas de constructeur par défaut pour Parent
- C) OK, x est initialisé à 0
- D) Comportement indéfini

## Question 2.14
Avec l'héritage virtuel, qui doit initialiser la classe virtuelle ?
```cpp
class Animal { };
class Herbivore : public virtual Animal { };
class Carnivore : public virtual Animal { };
class Omnivore : public Herbivore, public Carnivore { };
```
- A) Herbivore et Carnivore
- B) Omnivore (la classe finale)
- C) Animal lui-même
- D) Personne

## Question 2.15
Cette initialisation est-elle correcte pour un héritage virtuel ?
```cpp
class Omnivore : public Herbivore, public Carnivore {
public:
    Omnivore(int a, double x, double y)
        : Animal(a), Herbivore(a, x), Carnivore(a, y) { }
};
```
- A) Oui
- B) Non, manque l'appel direct à Animal
- C) Non, trop d'appels
- D) Non, syntaxe invalide

---

# PARTIE 3 : Redéfinition de membres (15 questions)

## Question 3.1
Quelle est la différence entre surcharge et redéfinition ?
- A) Aucune, c'est la même chose
- B) Surcharge = même classe, Redéfinition = classes différentes de la hiérarchie
- C) Surcharge = classes différentes, Redéfinition = même classe
- D) Surcharge est en C++, Redéfinition en Java

## Question 3.2
Comment appelle-t-on le phénomène quand une méthode enfant cache celle du parent ?
- A) Overloading (surcharge)
- B) Overriding (redéfinition/masquage)
- C) Polymorphisme
- D) Encapsulation

## Question 3.3
Quelle méthode `area()` est appelée ?
```cpp
Box box;
cout << box.area();
```
- A) Rectangle::area()
- B) Box::area()
- C) Les deux
- D) Erreur de compilation

## Question 3.4
Comment appeler explicitement la méthode du parent depuis un objet enfant ?
- A) `box.area()`
- B) `box.Rectangle::area()`
- C) `box.super.area()`
- D) `box->Parent::area()`

## Question 3.5
Que fait ce code ?
```cpp
class Box : public Rectangle {
public:
    double area() {
        return Rectangle::area() * 2;
    }
};
```
- A) Erreur de compilation
- B) Redéfinit area() en réutilisant celle du parent
- C) Appelle récursivement Box::area()
- D) Ne compile pas

## Question 3.6
Dans cette hiérarchie, que fait `d.f()` ?
```cpp
class A { void f() { cout << "A"; } };
class B : public A { };
class C : public B { void f() { cout << "C"; } };
class D : public C { };

D d;
d.f();
```
- A) Affiche "A"
- B) Affiche "C"
- C) Erreur
- D) Affiche "AC"

## Question 3.7
Peut-on redéfinir un attribut dans une classe enfant ?
```cpp
class Parent {
protected:
    int value;
};

class Child : public Parent {
private:
    int value;  // Même nom
};
```
- A) Oui, mais déconseillé
- B) Non, erreur de compilation
- C) Oui, c'est une bonne pratique
- D) Seulement si les types sont différents

## Question 3.8
Que se passe-t-il si on redéfinit une méthode avec une signature différente ?
```cpp
class Parent {
    void display(int x) { }
};

class Child : public Parent {
    void display(double x) { }
};
```
- A) Surcharge (les deux méthodes coexistent)
- B) Redéfinition (masquage de Parent::display)
- C) Erreur de compilation
- D) Polymorphisme

## Question 3.9
Comment rendre les deux méthodes `display` accessibles depuis Child ?
```cpp
class Child : public Parent {
    void display(double x) { }
public:
    // ???
};
```
- A) `using Parent::display;`
- B) `import Parent::display;`
- C) `inherit Parent::display;`
- D) Impossible

## Question 3.10
Pourquoi utilise-t-on le préfixe `Rectangle::` dans cet opérateur ?
```cpp
Box& operator=(const Box &b) {
    Rectangle::operator=(b);
    height = b.height;
    return *this;
}
```
- A) Pour éviter une récursion infinie
- B) C'est optionnel
- C) Pour appeler la bonne version
- D) A et C

## Question 3.11
Cette méthode redéfinie est-elle correcte ?
```cpp
class Box : public Rectangle {
    double area() {
        if (height == 0)
            return Rectangle::area();
        else
            return 2 * (length*width + height*width + length*height);
    }
};
```
- A) Oui
- B) Non, syntaxe invalide
- C) Non, récursion infinie
- D) Non, height est private

## Question 3.12
Quelle affirmation est FAUSSE sur la redéfinition ?
- A) La méthode enfant masque celle du parent
- B) On peut appeler la version parent avec `::`
- C) C'est une forme de polymorphisme statique
- D) Les deux méthodes ont forcément la même signature

## Question 3.13
Combien de méthodes `display` sont accessibles depuis un objet `Child` ?
```cpp
class Parent {
public:
    void display() { cout << "Parent"; }
};

class Child : public Parent {
public:
    void display() { cout << "Child"; }
};
```
- A) 0
- B) 1 (seulement Child::display)
- C) 2 (les deux, mais Parent::display est masquée)
- D) 2 (les deux, aucune n'est masquée)

## Question 3.14
Que se passe-t-il lors de cette conversion ?
```cpp
Child c;
Parent p = c;
p.display();  // Quelle version ?
```
- A) Child::display() (polymorphisme)
- B) Parent::display() (tranche l'objet)
- C) Erreur de compilation
- D) Erreur à l'exécution

## Question 3.15
Comment implémenter une méthode enfant qui appelle d'abord celle du parent ?
- A) Impossible
- B) `void method() { Parent::method(); /* code enfant */ }`
- C) `void method() { super.method(); /* code enfant */ }`
- D) `void method() { this->Parent::method(); /* code enfant */ }`

---

# PARTIE 4 : Héritage multiple (15 questions)

## Question 4.1
Quelle est la syntaxe correcte pour un héritage multiple ?
- A) `class C : public A, public B { };`
- B) `class C : public A and B { };`
- C) `class C extends A, B { };`
- D) `class C : A, B { };`

## Question 4.2
Qu'est-ce que le problème d'ambiguïté en héritage multiple ?
- A) Le compilateur ne sait pas quelle méthode appeler
- B) Trop de mémoire utilisée
- C) Compilation lente
- D) Impossible d'hériter de plusieurs classes

## Question 4.3
Que se passe-t-il ici ?
```cpp
class Herbivore { void display() { } };
class Carnivore { void display() { } };
class Omnivore : public Herbivore, public Carnivore { };

Omnivore o;
o.display();
```
- A) Appelle Herbivore::display()
- B) Appelle Carnivore::display()
- C) Erreur : ambiguïté
- D) Appelle les deux

## Question 4.4
Quelle est la MEILLEURE solution pour résoudre l'ambiguïté ?
- A) Utiliser l'opérateur `::`
- B) Utiliser `using Parent::method;`
- C) Redéfinir la méthode dans la classe enfant
- D) Supprimer une des classes parentes

## Question 4.5
Que fait cette directive ?
```cpp
class Omnivore : public Herbivore, public Carnivore {
public:
    using Carnivore::display;
};
```
- A) Utilise uniquement Carnivore::display()
- B) Permet d'appeler les deux versions
- C) Crée une erreur de compilation
- D) N'a aucun effet

## Question 4.6
Comment appeler explicitement les deux versions de `display()` ?
```cpp
Omnivore o;
```
- A) `o.display();`
- B) `o.Herbivore::display(); o.Carnivore::display();`
- C) `o.super::display();`
- D) Impossible

## Question 4.7
Qu'est-ce que le problème du "diamant" en héritage ?
```
    Animal
    /    \
   /      \
Herbivore Carnivore
   \      /
    \    /
   Omnivore
```
- A) Trop de niveaux d'héritage
- B) Duplication des attributs d'Animal dans Omnivore
- C) Impossibilité d'hériter
- D) Problème de performance

## Question 4.8
Quelle est la solution au problème du diamant ?
- A) Supprimer l'héritage multiple
- B) Héritage virtuel
- C) Héritage privé
- D) Aucune solution

## Question 4.9
Quelle est la syntaxe de l'héritage virtuel ?
- A) `class Child : virtual public Parent { };`
- B) `class Child : public virtual Parent { };`
- C) A et B sont correctes
- D) `class Child : virtual Parent { };`

## Question 4.10
Que se passe-t-il sans héritage virtuel dans ce cas ?
```cpp
class Herbivore : public Animal { };
class Carnivore : public Animal { };
class Omnivore : public Herbivore, public Carnivore { };
```
- A) Une seule copie d'Animal dans Omnivore
- B) Deux copies d'Animal dans Omnivore
- C) Erreur de compilation
- D) Animal n'est pas hérité

## Question 4.11
Avec l'héritage virtuel, qui initialise la classe virtuelle ?
```cpp
class Herbivore : public virtual Animal { };
class Carnivore : public virtual Animal { };
class Omnivore : public Herbivore, public Carnivore { };
```
- A) Herbivore
- B) Carnivore
- C) Omnivore
- D) Animal lui-même

## Question 4.12
Cette initialisation est-elle correcte avec héritage virtuel ?
```cpp
class Omnivore : public Herbivore, public Carnivore {
public:
    Omnivore(int a, double x, double y)
        : Herbivore(a, x), Carnivore(a, y) { }
};
```
- A) Oui
- B) Non, manque l'appel direct à Animal
- C) Oui, si Animal a un constructeur par défaut
- D) Non, trop d'appels

## Question 4.13
Quel problème rencontre-t-on ici ?
```cpp
class Omnivore : public Herbivore, public Carnivore {
    void display() {
        cout << age;  // age est dans Animal (hérité 2 fois sans virtual)
    }
};
```
- A) Aucun problème
- B) Ambiguïté : Herbivore::age ou Carnivore::age ?
- C) age est private
- D) age n'existe pas

## Question 4.14
Comment résoudre l'ambiguïté de la question précédente SANS héritage virtuel ?
- A) `cout << age;` (compile automatiquement)
- B) `cout << Herbivore::age;` (mais 2 copies subsistent)
- C) `cout << Animal::age;`
- D) Impossible

## Question 4.15
Quelle affirmation est VRAIE sur l'héritage virtuel ?
- A) Il supprime l'héritage multiple
- B) Il évite la duplication de la classe de base commune
- C) Il rend tous les membres virtuels
- D) Il est obligatoire en C++

---

# QUESTIONS BONUS (5 questions)

## Question B.1
Combien de constructeurs sont appelés lors de cette déclaration ?
```cpp
class A { };
class B : public A { };
class C : public B { };

C c;
```
- A) 1
- B) 2
- C) 3
- D) 0

## Question B.2
Que se passe-t-il lors de cette affectation ?
```cpp
Parent p1, p2;
Child c;
p1 = c;  // Child → Parent
p2 = p1; // Parent → Parent
```
- A) Deux erreurs
- B) Première ligne OK, deuxième erreur
- C) Les deux sont OK
- D) Première ligne erreur, deuxième OK

## Question B.3
Quelle est la sortie ?
```cpp
class Parent {
public:
    void display() { cout << "Parent "; }
};

class Child : public Parent {
public:
    void display() {
        Parent::display();
        cout << "Child ";
    }
};

Child c;
c.display();
```
- A) `Parent`
- B) `Child`
- C) `Parent Child`
- D) Erreur

## Question B.4
Combien de fois le destructeur de `Animal` est-il appelé SANS héritage virtuel ?
```cpp
class Herbivore : public Animal { };
class Carnivore : public Animal { };
class Omnivore : public Herbivore, public Carnivore { };

{
    Omnivore o;
}  // Destruction ici
```
- A) 1
- B) 2
- C) 3
- D) 4

## Question B.5
Est-ce une bonne pratique de déclarer tous les héritages comme `virtual` par précaution ?
- A) Oui, ça évite les problèmes
- B) Non, ça a un coût en mémoire et performance
- C) Oui, c'est obligatoire en C++ moderne
- D) Non, c'est interdit

---

# RÉPONSES

## Partie 1 : Implémenter la relation d'héritage
| Q | Réponse | Explication |
|---|---------|-------------|
| 1.1 | B | Syntaxe : `class Child : visibility Parent` |
| 1.2 | C | `protected` = accessible dans la classe et descendants |
| 1.3 | B | Héritage public : protected reste protected |
| 1.4 | B | Non, jamais (membres private non hérités) |
| 1.5 | B | Héritage protected : public devient protected |
| 1.6 | C | Héritage private : public devient private (mais accessible) |
| 1.7 | A | Conversion enfant → parent OK, l'inverse NON |
| 1.8 | B | Conversion OK avec perte des membres spécifiques |
| 1.9 | C | Oui, avec héritage public (polymorphisme) |
| 1.10 | B | Type par défaut pour class = private |
| 1.11 | A | Type par défaut pour struct = public |
| 1.12 | C | Héritage multiple autorisé en C++ |
| 1.13 | B | Box hérite de length, width + a height |
| 1.14 | C | protected = classe + descendants |
| 1.15 | A | Oui, conversion implicite enfant → parent |

**Score /15**

## Partie 2 : Constructeurs, Destructeurs et Assignation
| Q | Réponse | Explication |
|---|---------|-------------|
| 2.1 | B | Non, les constructeurs ne sont pas hérités |
| 2.2 | B | Appeler le constructeur parent dans la liste d'initialisation |
| 2.3 | B | `Box(...) : Rectangle(x, y) { height = z; }` |
| 2.4 | B | Rectangle (parent) puis Box (enfant) |
| 2.5 | B | Appel automatique du constructeur par défaut du parent |
| 2.6 | B | Non, les destructeurs ne sont pas hérités |
| 2.7 | B | Box (enfant) puis Rectangle (parent) - ordre inverse |
| 2.8 | B | Non, appel automatique (implicite) |
| 2.9 | B | Génération automatique avec appel du parent |
| 2.10 | B | Oui, appel manuel avec `Parent::operator=()` |
| 2.11 | B | `Rectangle::operator=(b);` |
| 2.12 | B | 2 constructeurs (Rectangle puis Box) |
| 2.13 | B | Erreur : pas de constructeur par défaut pour Parent |
| 2.14 | B | Omnivore (la classe finale) initialise Animal |
| 2.15 | A | Oui, correct (appel direct à Animal) |

**Score /15**

## Partie 3 : Redéfinition de membres
| Q | Réponse | Explication |
|---|---------|-------------|
| 3.1 | B | Surcharge = même classe, Redéfinition = hiérarchie |
| 3.2 | B | Overriding (redéfinition/masquage) |
| 3.3 | B | Box::area() (la version enfant) |
| 3.4 | B | `box.Rectangle::area()` |
| 3.5 | B | Redéfinition en réutilisant la méthode parent |
| 3.6 | B | Affiche "C" (première version en remontant) |
| 3.7 | A | Oui possible, mais déconseillé (masquage) |
| 3.8 | B | Redéfinition (masquage), pas surcharge |
| 3.9 | A | `using Parent::display;` |
| 3.10 | D | Éviter récursion + appeler la bonne version |
| 3.11 | A | Oui, correcte (réutilise Rectangle::area) |
| 3.12 | D | FAUX : les signatures peuvent différer |
| 3.13 | C | 2 versions, mais Parent::display est masquée |
| 3.14 | B | Parent::display() (slicing/tranchage) |
| 3.15 | B | `Parent::method();` puis code enfant |

**Score /15**

## Partie 4 : Héritage multiple
| Q | Réponse | Explication |
|---|---------|-------------|
| 4.1 | A | `class C : public A, public B { };` |
| 4.2 | A | Le compilateur ne sait pas quelle méthode choisir |
| 4.3 | C | Erreur : ambiguïté (les deux ont display) |
| 4.4 | C | Redéfinir dans l'enfant (garde le contrôle) |
| 4.5 | A | Utilise uniquement Carnivore::display() |
| 4.6 | B | `o.Herbivore::display(); o.Carnivore::display();` |
| 4.7 | B | Duplication des attributs d'Animal |
| 4.8 | B | Héritage virtuel |
| 4.9 | C | Les deux syntaxes sont correctes |
| 4.10 | B | Deux copies d'Animal (problème du diamant) |
| 4.11 | C | Omnivore (classe finale) initialise Animal |
| 4.12 | C | Oui, si Animal a un constructeur par défaut |
| 4.13 | B | Ambiguïté : Herbivore::age ou Carnivore::age ? |
| 4.14 | B | `Herbivore::age` ou `Carnivore::age` (2 copies) |
| 4.15 | B | Évite la duplication de la classe de base |

**Score /15**

## Questions Bonus
| Q | Réponse | Explication |
|---|---------|-------------|
| B.1 | C | 3 constructeurs (A, B, C) |
| B.2 | C | Les deux OK (enfant→parent, parent→parent) |
| B.3 | C | Affiche "Parent Child" |
| B.4 | B | 2 destructeurs Animal (2 copies d'Animal) |
| B.5 | B | Non, coût mémoire/performance inutile |

**Score /5**

---

# BARÈME FINAL

**Score Total : /65**

- **58-65** : Excellent (89-100%) - Maîtrise parfaite de l'héritage
- **52-57** : Très bien (80-88%) - Bonne compréhension
- **45-51** : Bien (69-79%) - Compréhension solide
- **39-44** : Assez bien (60-68%) - Bases acquises
- **33-38** : Passable (50-59%) - Revoir certains points
- **< 33** : Insuffisant - Révision complète nécessaire

---

# ANALYSE DES ERREURS PAR PARTIE

## Si vous avez des erreurs en Partie 1 (Relation d'héritage) :
Révisez :
- Syntaxe de déclaration : `class Child : visibility Parent`
- Tableau de visibilité (public/protected/private)
- Le mot-clé `protected`
- Les conversions objet/pointeur enfant → parent

## Si vous avez des erreurs en Partie 2 (Constructeurs/Destructeurs) :
Révisez :
- Appel du constructeur parent dans la liste d'initialisation
- Ordre d'appel : parent → enfant (construction), inverse (destruction)
- Opérateur d'affectation : appel manuel avec `Parent::operator=()`
- Héritage virtuel : classe finale initialise la classe virtuelle

## Si vous avez des erreurs en Partie 3 (Redéfinition) :
Révisez :
- Différence surcharge vs redéfinition
- Masquage (hiding) des méthodes
- Opérateur de résolution de portée `::`
- Réutilisation de la méthode parent dans l'enfant

## Si vous avez des erreurs en Partie 4 (Héritage multiple) :
Révisez :
- Syntaxe héritage multiple
- Problème d'ambiguïté et ses 3 solutions
- Problème du diamant (duplication)
- Héritage virtuel : `public virtual Parent`
- Initialisation avec héritage virtuel

---

# CONCEPTS CLÉS À RETENIR

## Partie 1 : Relation d'héritage
✓ Syntaxe : `class Child : visibility Parent`
✓ `protected` = accessible dans la classe ET ses descendants
✓ Membres `private` du parent = jamais accessibles dans l'enfant
✓ Conversion enfant → parent : OK (perte)
✓ Conversion parent → enfant : NON

## Partie 2 : Constructeurs/Destructeurs
✓ Constructeurs/destructeurs NON hérités
✓ Ordre construction : parent → enfant
✓ Ordre destruction : enfant → parent
✓ Appel constructeur parent : liste d'initialisation
✓ Appel destructeur parent : automatique
✓ Opérateur= : appel manuel si redéfini

## Partie 3 : Redéfinition
✓ Redéfinition ≠ Surcharge (hiérarchie vs même classe)
✓ Masquage (hiding) : méthode enfant cache celle du parent
✓ `::` pour forcer l'appel de la méthode parent
✓ Réutilisation possible : `Parent::method()`

## Partie 4 : Héritage multiple
✓ Syntaxe : `class C : public A, public B`
✓ Problème d'ambiguïté → solution : redéfinir
✓ Problème du diamant → duplication d'attributs
✓ Solution : héritage virtuel `public virtual Parent`
✓ Avec virtual : classe finale initialise classe virtuelle

---

# ERREURS FRÉQUENTES À ÉVITER

❌ **Ne PAS** oublier d'appeler le constructeur du parent
❌ **Ne PAS** essayer d'accéder aux membres `private` du parent
❌ **Ne PAS** oublier `Parent::operator=()` si on redéfinit l'opérateur
❌ **Ne PAS** laisser une ambiguïté en héritage multiple sans la résoudre
❌ **Ne PAS** oublier `virtual` en cas de problème du diamant
❌ **Ne PAS** oublier que la classe finale initialise la classe virtuelle

---

**Bon courage pour le QCM ! 🎯**
