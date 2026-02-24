# QCM C++ - Chapitre 6 : Polymorphisme (Méthodes Virtuelles, Classes Abstraites, Collections)

## Instructions
- **60 questions** au total (20 par partie)
- **3 parties** thématiques pour une progression pédagogique
- **1 seule bonne réponse** par question (sauf indication contraire)
- **Barème** : 1 point par bonne réponse
- **Temps conseillé** : 60 minutes
- **Les réponses sont à la fin du document**

---

# PARTIE 1 : Méthodes Virtuelles (20 questions)

## Question 1.1
En C++, quel est le comportement par défaut des méthodes (sans mot-clé `virtual`) ?
- A) Elles sont polymorphes par défaut
- B) Elles ne sont PAS polymorphes (liaison statique)
- C) Elles sont toujours virtuelles
- D) Cela dépend du compilateur

## Question 1.2
Quel mot-clé permet d'activer le polymorphisme en C++ ?
- A) `abstract`
- B) `override`
- C) `virtual`
- D) `dynamic`

## Question 1.3
Que signifie "liaison statique" (static binding) ?
- A) Le choix de la méthode se fait à l'exécution
- B) Le choix de la méthode se fait à la compilation
- C) La méthode ne peut pas être modifiée
- D) La méthode est privée

## Question 1.4
Que signifie "liaison dynamique" (dynamic binding) ?
- A) Le choix de la méthode se fait à l'exécution
- B) Le choix de la méthode se fait à la compilation
- C) La méthode peut être modifiée pendant l'exécution
- D) La méthode est allouée dynamiquement

## Question 1.5
Où doit-on placer le mot-clé `virtual` ?
- A) Dans la classe parent uniquement, dans la déclaration
- B) Dans la classe enfant uniquement
- C) Dans l'implémentation (.cpp)
- D) Partout (parent et enfant, .h et .cpp)

## Question 1.6
Dans cet exemple, quel est le résultat de `box.paint()` SANS virtual ?
```cpp
class Rectangle {
    double area() { return length * width; }
    double paint() { return 3 * area(); }
};
class Box : public Rectangle {
    double area() { return 2*(l*w + h*w + l*h); }  // Surface complète
};
Box box(2, 3, 4);  // Surface = 52
box.paint();
```
- A) 156 (correct)
- B) 18 (incorrect - utilise Rectangle::area())
- C) 52
- D) Erreur de compilation

## Question 1.7
Dans le même exemple qu'en 1.6, quel est le résultat avec `virtual` devant `area()` ?
- A) 156 (correct)
- B) 18
- C) 52
- D) Erreur

## Question 1.8
Doit-on répéter le mot-clé `virtual` dans les classes enfants ?
- A) Oui, obligatoire
- B) Non, c'est automatique
- C) Oui, sinon pas de polymorphisme
- D) Cela dépend

## Question 1.9
Pour que le polymorphisme fonctionne, les redéfinitions doivent avoir :
- A) Des noms différents
- B) La même signature (nom, paramètres, type de retour)
- C) Des paramètres différents
- D) Un type de retour différent

## Question 1.10
Quel type de passage permet de conserver le polymorphisme ?
```cpp
void paint(Rectangle r) { return 3 * r.area(); }  // Passage par valeur
void paint(Rectangle &r) { return 3 * r.area(); } // Passage par référence
```
- A) Passage par valeur uniquement
- B) Passage par référence ou pointeur
- C) Les deux
- D) Aucun

## Question 1.11
Que se passe-t-il ici AVEC `virtual` ?
```cpp
Rectangle *rec = new Box(2, 3, 4);
cout << rec->area();
```
- A) Appelle Rectangle::area()
- B) Appelle Box::area()
- C) Erreur de compilation
- D) Comportement indéfini

## Question 1.12
Pourquoi déclare-t-on le destructeur `virtual` dans une classe de base ?
- A) Ce n'est pas nécessaire
- B) Pour éviter les fuites mémoire lors de la destruction via un pointeur parent
- C) Pour améliorer les performances
- D) Pour permettre l'héritage

## Question 1.13
Que se passe-t-il SANS destructeur virtuel ?
```cpp
class Rectangle {
    ~Rectangle() { }  // NON virtual
};
Rectangle *rec = new Box(2, 3, 4);
delete rec;
```
- A) Destruction complète de Box
- B) Seule la partie Rectangle est détruite (fuite mémoire)
- C) Erreur de compilation
- D) Aucun problème

## Question 1.14
Quelle est la syntaxe correcte pour un destructeur virtuel ?
- A) `virtual void ~ClassName() { }`
- B) `virtual ~ClassName() { }`
- C) `~virtual ClassName() { }`
- D) `ClassName::~virtual() { }`

## Question 1.15
Le polymorphisme des destructeurs fonctionne-t-il malgré des noms différents ?
```cpp
~Rectangle() et ~Box()
```
- A) Non, les noms doivent être identiques
- B) Oui, c'est le SEUL cas où le polymorphisme fonctionne avec des noms différents
- C) Non, erreur de compilation
- D) Seulement avec héritage virtuel

## Question 1.16
Cette fonction bénéficie-t-elle du polymorphisme AVEC `virtual` ?
```cpp
void display(Rectangle r) {  // Passage par VALEUR
    cout << r.area();
}
Box box(2, 3, 4);
display(box);
```
- A) Oui, appelle Box::area()
- B) Non, appelle Rectangle::area() (slicing)
- C) Erreur de compilation
- D) Comportement indéfini

## Question 1.17
Comment corriger la question précédente pour conserver le polymorphisme ?
- A) Ajouter `virtual` devant `display`
- B) Passer par référence : `void display(Rectangle &r)`
- C) Utiliser un cast
- D) Impossible

## Question 1.18
Quel est le principe fondamental du polymorphisme avec `virtual` ?
- A) Le type du pointeur détermine la méthode appelée
- B) Le type RÉEL de l'objet détermine la méthode appelée
- C) Les deux méthodes sont appelées
- D) La méthode parent est toujours appelée

## Question 1.19
Peut-on mettre `virtual` sur un attribut ?
```cpp
virtual int value;
```
- A) Oui
- B) Non, seulement sur les méthodes
- C) Oui, mais déconseillé
- D) Oui, avec `virtual static`

## Question 1.20
Quelle affirmation est FAUSSE sur les méthodes virtuelles ?
- A) Le mot-clé `virtual` active la liaison dynamique
- B) Les redéfinitions doivent avoir la même signature
- C) `virtual` doit être répété dans toutes les classes enfants
- D) Le destructeur devrait toujours être virtuel dans une classe de base

---

# PARTIE 2 : Classes Abstraites (20 questions)

## Question 2.1
Qu'est-ce qu'une classe abstraite ?
- A) Une classe avec au moins une méthode abstraite
- B) Une classe sans constructeur
- C) Une classe sans attributs
- D) Une classe privée

## Question 2.2
Quelle est la syntaxe d'une méthode abstraite (pure virtual) ?
- A) `abstract double area();`
- B) `virtual double area() = 0;`
- C) `virtual abstract double area();`
- D) `double area() = abstract;`

## Question 2.3
Peut-on instancier une classe abstraite ?
```cpp
class Shape {
    virtual double area() = 0;
};
Shape s;
```
- A) Oui
- B) Non, erreur de compilation
- C) Oui, si on implémente area()
- D) Seulement avec `new`

## Question 2.4
Peut-on déclarer un pointeur vers une classe abstraite ?
```cpp
Shape *s;
```
- A) Non
- B) Oui
- C) Seulement si Shape n'est pas abstraite
- D) Seulement avec un cast

## Question 2.5
Si une classe enfant n'implémente pas toutes les méthodes abstraites héritées, que se passe-t-il ?
- A) Erreur de compilation
- B) Elle reste abstraite
- C) Les méthodes sont implémentées automatiquement
- D) Elle devient concrète

## Question 2.6
Qu'est-ce qu'une interface en C++ ?
- A) Une classe avec au moins une méthode abstraite
- B) Une classe avec uniquement des méthodes abstraites et aucun attribut
- C) Une classe avec un mot-clé spécial `interface`
- D) Ça n'existe pas en C++

## Question 2.7
Une méthode abstraite est-elle automatiquement virtuelle ?
- A) Non
- B) Oui
- C) Seulement si on ajoute `virtual`
- D) Cela dépend

## Question 2.8
Comment note-t-on une classe abstraite en UML ?
- A) `<abstract>` ou nom en italique
- B) `<<abstract>>` ou nom en italique
- C) `[abstract]`
- D) Pas de notation spéciale

## Question 2.9
Cette classe est-elle abstraite ?
```cpp
class Shape {
public:
    virtual double area();      // Pas de = 0
    virtual double perimeter() = 0;
};
```
- A) Oui
- B) Non
- C) Seulement si area() n'est pas implémentée
- D) Erreur de compilation

## Question 2.10
Pourquoi utilise-t-on des classes abstraites ?
- A) Pour améliorer les performances
- B) Pour factoriser le code commun et définir un contrat
- C) Pour empêcher l'héritage
- D) C'est obligatoire en POO

## Question 2.11
Cette utilisation est-elle valide ?
```cpp
Shape *s = new Circle(5);
cout << s->area();
delete s;
```
- A) Non, Shape est abstraite
- B) Oui, le pointeur est valide même si Shape est abstraite
- C) Erreur à l'exécution
- D) Fonctionne seulement si Shape a un constructeur

## Question 2.12
Cette fonction est-elle valide ?
```cpp
void displayInfo(Shape &shape) {
    cout << shape.area();
}
Circle c(5);
displayInfo(c);
```
- A) Non, Shape est abstraite
- B) Oui, passage par référence valide
- C) Erreur de compilation
- D) Fonctionne seulement avec un pointeur

## Question 2.13
Quelle différence entre classe abstraite et interface ?
- A) Aucune
- B) Interface = que méthodes abstraites, Classe abstraite = peut avoir méthodes concrètes et attributs
- C) Interface est en Java, pas en C++
- D) Interface ne peut pas être héritée

## Question 2.14
Cette classe Rhombus est-elle abstraite ?
```cpp
class Shape {
    virtual double area() = 0;
    virtual double perimeter() = 0;
};
class Rhombus : public Shape {
    double perimeter() { return 4 * side; }
    // area() NON implémentée
};
```
- A) Non, elle est concrète
- B) Oui, elle reste abstraite (area() manquante)
- C) Erreur de compilation
- D) Cela dépend

## Question 2.15
Quel est le message d'erreur typique lors de l'instanciation d'une classe abstraite ?
- A) "cannot instantiate class"
- B) "cannot declare variable to be of abstract type"
- C) "abstract class error"
- D) "pure virtual function"

## Question 2.16
Peut-on avoir un constructeur dans une classe abstraite ?
- A) Non
- B) Oui, pour initialiser les attributs communs
- C) Seulement un constructeur par défaut
- D) Seulement si la classe n'a pas de méthodes abstraites

## Question 2.17
Cette classe est-elle une interface ?
```cpp
class BinaryLogicOperator {
protected:
    bool input1, input2;
public:
    virtual bool output() = 0;
};
```
- A) Oui
- B) Non, elle a des attributs
- C) Oui, si output() n'est pas implémentée
- D) Erreur de compilation

## Question 2.18
Comment implémenter une méthode abstraite dans une classe enfant ?
- A) Redéclarer avec `= 0`
- B) Fournir une implémentation (corps de fonction)
- C) Utiliser `override`
- D) Appeler la version parent

## Question 2.19
Combien de méthodes abstraites minimum pour qu'une classe soit abstraite ?
- A) 0
- B) 1
- C) 2
- D) Toutes les méthodes

## Question 2.20
Le polymorphisme fonctionne-t-il automatiquement avec les méthodes abstraites ?
- A) Non, il faut ajouter `virtual`
- B) Oui, automatiquement
- C) Seulement avec des pointeurs
- D) Seulement avec des références

---

# PARTIE 3 : Collections d'Objets (20 questions)

## Question 3.1
Qu'est-ce qu'une collection hétérogène ?
- A) Un ensemble d'objets de types complètement différents
- B) Un ensemble d'objets héritant d'une classe commune mais de classes dérivées différentes
- C) Un tableau de types primitifs
- D) Une liste de pointeurs void

## Question 3.2
Pourquoi utiliser un tableau de POINTEURS plutôt qu'un tableau d'objets ?
```cpp
Shape drawing[4];     // Tableau d'objets
Shape *drawing[4];    // Tableau de pointeurs
```
- A) Les pointeurs sont plus rapides
- B) Pour préserver le polymorphisme et gérer les classes abstraites
- C) C'est obligatoire en C++
- D) Pour économiser de la mémoire

## Question 3.3
Quel problème rencontre-t-on avec un tableau d'objets ?
```cpp
Shape drawing[4];  // Si Shape est abstraite
```
- A) Compilation impossible (classe abstraite)
- B) Perte du polymorphisme (slicing)
- C) A et B
- D) Aucun problème

## Question 3.4
Cette déclaration est-elle valide ?
```cpp
Shape *drawing[4];  // Shape est abstraite
```
- A) Non, Shape est abstraite
- B) Oui, on déclare des pointeurs, pas des objets
- C) Seulement si Shape a un constructeur
- D) Erreur à l'exécution

## Question 3.5
Comment allouer des objets de types différents dans une collection ?
```cpp
Shape *shapes[3];
```
- A) `shapes[0] = new Shape();`
- B) `shapes[0] = new Circle(5);`
- C) `shapes[0] = Circle(5);`
- D) `shapes[0] = &Circle(5);`

## Question 3.6
Le polymorphisme fonctionne-t-il dans cette boucle ?
```cpp
Shape *shapes[4];
shapes[0] = new Circle(2);
shapes[1] = new Rectangle(3, 4);
for(int i = 0; i < 2; i++) {
    cout << shapes[i]->area();
}
```
- A) Non, appelle toujours Shape::area()
- B) Oui, appelle Circle::area() puis Rectangle::area()
- C) Erreur de compilation
- D) Comportement indéfini

## Question 3.7
Que faut-il impérativement faire après avoir utilisé une collection de pointeurs ?
```cpp
Shape *shapes[4];
shapes[0] = new Circle(2);
// Utilisation...
```
- A) Rien
- B) Libérer la mémoire avec `delete`
- C) Appeler `free()`
- D) Appeler le destructeur manuellement

## Question 3.8
Pourquoi le destructeur virtuel est-il crucial avec les collections ?
```cpp
Shape *s = new Circle(5);
delete s;  // Sans destructeur virtuel
```
- A) Ce n'est pas important
- B) Pour éviter les fuites mémoire (destruction complète)
- C) Pour améliorer les performances
- D) Pour permettre le polymorphisme

## Question 3.9
Quelle est la syntaxe correcte pour libérer une collection ?
```cpp
Shape *shapes[4];
// ... allocation et utilisation
```
- A) `delete shapes;`
- B) `delete[] shapes;`
- C) `for(int i=0; i<4; i++) delete shapes[i];`
- D) `free(shapes);`

## Question 3.10
Quelle limitation ont les tableaux statiques ?
```cpp
Shape *shapes[10];
```
- A) Taille fixée à la compilation
- B) Trop lents
- C) Ne supportent pas le polymorphisme
- D) Impossibles à libérer

## Question 3.11
Quelle structure est préférable pour une collection dynamique ?
- A) Tableau statique
- B) `std::vector`
- C) Tableau de taille variable
- D) Liste chaînée manuelle

## Question 3.12
Cette utilisation de `std::vector` est-elle correcte ?
```cpp
std::vector<Shape*> shapes;
shapes.push_back(new Circle(2));
shapes.push_back(new Rectangle(3, 4));
for(auto s : shapes) {
    cout << s->area();
}
```
- A) Non, erreur de syntaxe
- B) Oui, mais il manque la libération mémoire
- C) Non, Shape est abstraite
- D) Oui, vector gère automatiquement la mémoire

## Question 3.13
Quelle est l'approche moderne recommandée pour gérer la mémoire ?
```cpp
std::vector<???> shapes;
```
- A) `std::vector<Shape*>`
- B) `std::vector<Shape>`
- C) `std::vector<std::unique_ptr<Shape>>`
- D) `std::vector<std::shared_ptr<Shape>>`

## Question 3.14
Avec `std::unique_ptr`, doit-on appeler `delete` ?
```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Circle>(2));
```
- A) Oui, obligatoire
- B) Non, libération automatique
- C) Seulement si erreur
- D) Seulement à la fin du programme

## Question 3.15
Cette fonction est-elle correcte ?
```cpp
double totalArea(Shape **shapes, int n) {
    double total = 0;
    for(int i = 0; i < n; i++) {
        total += shapes[i]->area();
    }
    return total;
}
```
- A) Non, erreur de syntaxe
- B) Oui, calcule la surface totale
- C) Non, Shape est abstraite
- D) Non, mauvais type de paramètre

## Question 3.16
Comment passer un tableau de pointeurs à une fonction ?
```cpp
Shape *shapes[10];
void process(???) { }
```
- A) `void process(Shape shapes[])`
- B) `void process(Shape *shapes[])`
- C) `void process(Shape **shapes, int size)`
- D) B et C

## Question 3.17
Quel avantage principal des collections hétérogènes polymorphes ?
- A) Performance
- B) Traiter différents types d'objets de manière uniforme
- C) Économie de mémoire
- D) Facilité de compilation

## Question 3.18
Cette collection est-elle valide SANS héritage virtuel ?
```cpp
class Herbivore : public Animal { };
class Carnivore : public Animal { };
class Omnivore : public Herbivore, public Carnivore { };

BinaryLogicOperator *gates[5];
gates[0] = new AND(true, true);
gates[1] = new OR(false, true);
```
- A) Non, problème du diamant
- B) Oui, pas de rapport avec le diamant
- C) Erreur de compilation
- D) Fonctionne mais avec duplication

## Question 3.19
Que se passe-t-il à la fin de ce bloc ?
```cpp
{
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2));
    shapes.push_back(std::make_unique<Rectangle>(3, 4));
}  // Fin du bloc
```
- A) Fuite mémoire
- B) Destruction automatique de tous les objets
- C) Erreur à l'exécution
- D) Les objets persistent

## Question 3.20
Quelle est la différence entre ces deux approches ?
```cpp
Shape *shapes[10];                           // Approche 1
std::vector<std::unique_ptr<Shape>> shapes;  // Approche 2
```
- A) Aucune différence
- B) Approche 1 = taille fixe + gestion manuelle, Approche 2 = dynamique + gestion auto
- C) Approche 1 est plus moderne
- D) Approche 2 ne supporte pas le polymorphisme

---

# QUESTIONS BONUS (5 questions)

## Question B.1
Quelle est la sortie de ce programme ?
```cpp
class Parent {
public:
    virtual void display() { cout << "Parent "; }
};
class Child : public Parent {
public:
    void display() { cout << "Child "; }
};

Parent *p = new Child();
p->display();
delete p;
```
- A) `Parent`
- B) `Child`
- C) `Parent Child`
- D) Erreur

## Question B.2
Combien de destructeurs sont appelés ?
```cpp
class Shape {
public:
    virtual ~Shape() { cout << "~Shape "; }
};
class Circle : public Shape {
public:
    ~Circle() { cout << "~Circle "; }
};

Shape *s = new Circle(5);
delete s;
```
- A) 1 (~Shape)
- B) 1 (~Circle)
- C) 2 (~Circle puis ~Shape)
- D) 0

## Question B.3
Cette hiérarchie compile-t-elle ?
```cpp
class Animal {
public:
    virtual void eat() = 0;
};
class Dog : public Animal {
    // eat() NON implémentée
};
Dog d;
```
- A) Oui
- B) Non, Dog est abstraite (eat() manquante)
- C) Oui, si on utilise un pointeur
- D) Erreur à l'exécution

## Question B.4
Quelle est la sortie ?
```cpp
class A {
public:
    virtual void f() { cout << "A"; }
};
class B : public A {
public:
    void f() { cout << "B"; }
};
class C : public B {
public:
    void f() { cout << "C"; }
};

A *ptr = new C();
ptr->f();
delete ptr;
```
- A) `A`
- B) `B`
- C) `C`
- D) `ABC`

## Question B.5
Quel est le coût principal du polymorphisme avec `virtual` ?
- A) Aucun
- B) Léger surcoût en mémoire (vtable) et performance (indirection)
- C) Très lourd, à éviter
- D) Uniquement en mémoire

---

# RÉPONSES

## Partie 1 : Méthodes Virtuelles
| Q | Réponse | Explication |
|---|---------|-------------|
| 1.1 | B | Par défaut, liaison statique (pas de polymorphisme) |
| 1.2 | C | Mot-clé `virtual` pour le polymorphisme |
| 1.3 | B | Liaison statique = choix à la compilation |
| 1.4 | A | Liaison dynamique = choix à l'exécution |
| 1.5 | A | `virtual` dans la classe parent, déclaration uniquement |
| 1.6 | B | Sans virtual: appelle Rectangle::area() → 3*6 = 18 |
| 1.7 | A | Avec virtual: appelle Box::area() → 3*52 = 156 |
| 1.8 | B | Non, automatiquement virtuel dans les enfants |
| 1.9 | B | Même signature obligatoire |
| 1.10 | B | Passage par référence ou pointeur conserve le polymorphisme |
| 1.11 | B | Avec virtual: appelle Box::area() |
| 1.12 | B | Évite les fuites mémoire lors de la destruction |
| 1.13 | B | Seule la partie Rectangle détruite (fuite) |
| 1.14 | B | `virtual ~ClassName() { }` |
| 1.15 | B | Seul cas où polymorphisme fonctionne avec noms différents |
| 1.16 | B | Passage par valeur → slicing → perte polymorphisme |
| 1.17 | B | Passer par référence |
| 1.18 | B | Type RÉEL de l'objet détermine la méthode |
| 1.19 | B | Non, seulement sur les méthodes |
| 1.20 | C | FAUX: pas besoin de répéter `virtual` dans les enfants |

**Score /20**

## Partie 2 : Classes Abstraites
| Q | Réponse | Explication |
|---|---------|-------------|
| 2.1 | A | Classe avec au moins une méthode abstraite |
| 2.2 | B | `virtual type method() = 0;` |
| 2.3 | B | Non, erreur de compilation |
| 2.4 | B | Oui, pointeurs/références autorisés |
| 2.5 | B | Elle reste abstraite |
| 2.6 | B | Que méthodes abstraites + aucun attribut |
| 2.7 | B | Oui, abstraite implique virtuelle |
| 2.8 | B | `<<abstract>>` ou nom en italique |
| 2.9 | A | Oui, perimeter() est abstraite |
| 2.10 | B | Factoriser code + définir contrat |
| 2.11 | B | Oui, pointeur valide même si Shape abstraite |
| 2.12 | B | Oui, référence valide |
| 2.13 | B | Interface = que abstraites, Classe abstraite = mixte possible |
| 2.14 | B | Oui, reste abstraite (area() manquante) |
| 2.15 | B | "cannot declare variable to be of abstract type" |
| 2.16 | B | Oui, pour initialiser attributs communs |
| 2.17 | B | Non, elle a des attributs |
| 2.18 | B | Fournir une implémentation |
| 2.19 | B | Au moins 1 méthode abstraite |
| 2.20 | B | Oui, automatiquement (abstraite = virtuelle) |

**Score /20**

## Partie 3 : Collections d'Objets
| Q | Réponse | Explication |
|---|---------|-------------|
| 3.1 | B | Objets avec classe de base commune, classes dérivées différentes |
| 3.2 | B | Préserver polymorphisme + gérer classes abstraites |
| 3.3 | C | Impossible si abstraite + slicing si concrète |
| 3.4 | B | Oui, pointeurs valides même vers classe abstraite |
| 3.5 | B | `shapes[0] = new Circle(5);` |
| 3.6 | B | Oui, polymorphisme fonctionne |
| 3.7 | B | Libérer avec `delete` |
| 3.8 | B | Éviter fuites mémoire (destruction complète) |
| 3.9 | C | Boucle avec `delete shapes[i]` |
| 3.10 | A | Taille fixée à la compilation |
| 3.11 | B | `std::vector` pour collections dynamiques |
| 3.12 | B | Oui, mais manque libération (delete dans boucle) |
| 3.13 | C | `std::unique_ptr` pour gestion automatique |
| 3.14 | B | Non, libération automatique (RAII) |
| 3.15 | B | Oui, calcule surface totale |
| 3.16 | D | Les deux syntaxes B et C |
| 3.17 | B | Traiter différents types de manière uniforme |
| 3.18 | B | Oui, pas de rapport (BinaryLogicOperator ≠ Animal) |
| 3.19 | B | Destruction automatique (unique_ptr + fin de scope) |
| 3.20 | B | Approche 1 = fixe+manuel, Approche 2 = dynamique+auto |

**Score /20**

## Questions Bonus
| Q | Réponse | Explication |
|---|---------|-------------|
| B.1 | B | Polymorphisme: appelle Child::display() |
| B.2 | C | 2 destructeurs: ~Circle puis ~Shape (ordre inverse) |
| B.3 | B | Non, Dog abstraite (eat() non implémentée) |
| B.4 | C | Polymorphisme: type réel = C → affiche "C" |
| B.5 | B | Léger surcoût (vtable + indirection) |

**Score /5**

---

# BARÈME FINAL

**Score Total : /65**

- **58-65** : Excellent (89-100%) - Maîtrise parfaite du polymorphisme
- **52-57** : Très bien (80-88%) - Bonne compréhension
- **45-51** : Bien (69-79%) - Compréhension solide
- **39-44** : Assez bien (60-68%) - Bases acquises
- **33-38** : Passable (50-59%) - Revoir certains points
- **< 33** : Insuffisant - Révision complète nécessaire

---

# ANALYSE DES ERREURS PAR PARTIE

## Si vous avez des erreurs en Partie 1 (Méthodes Virtuelles) :
Révisez :
- Par défaut en C++, méthodes NON polymorphes (liaison statique)
- Mot-clé `virtual` dans la classe parent uniquement
- Liaison dynamique = choix à l'exécution selon type RÉEL
- Passage par référence/pointeur pour conserver le polymorphisme
- Destructeur virtuel obligatoire dans classe de base

## Si vous avez des erreurs en Partie 2 (Classes Abstraites) :
Révisez :
- Méthode abstraite = `virtual type method() = 0;`
- Classe abstraite = au moins 1 méthode abstraite
- Impossible d'instancier, mais pointeurs/références OK
- Interface = que méthodes abstraites + aucun attribut
- Méthode abstraite = automatiquement virtuelle

## Si vous avez des erreurs en Partie 3 (Collections) :
Révisez :
- Tableau de POINTEURS pour préserver polymorphisme
- Libération avec `delete` dans une boucle
- Destructeur virtuel crucial pour collections
- `std::vector<T*>` meilleur que tableaux statiques
- `std::unique_ptr` pour gestion automatique de la mémoire

---

# CONCEPTS CLÉS À RETENIR

## Partie 1 : Méthodes Virtuelles
✓ En C++, méthodes NON polymorphes par défaut
✓ `virtual` active la liaison dynamique (polymorphisme)
✓ Placer `virtual` dans la classe parent, déclaration uniquement
✓ Redéfinitions doivent avoir la MÊME signature
✓ Passage par référence/pointeur pour conserver polymorphisme
✓ Destructeur virtuel obligatoire dans classe de base

## Partie 2 : Classes Abstraites
✓ Classe abstraite = au moins 1 méthode abstraite
✓ Méthode abstraite = `virtual type method() = 0;`
✓ Impossible d'instancier une classe abstraite
✓ Pointeurs/références vers classe abstraite = OK
✓ Interface = que méthodes abstraites + aucun attribut
✓ Méthode abstraite = automatiquement virtuelle

## Partie 3 : Collections d'Objets
✓ Collection hétérogène = objets de classes dérivées différentes
✓ Tableau de POINTEURS (pas d'objets) pour polymorphisme
✓ Libération mémoire obligatoire (`delete` dans boucle)
✓ Destructeur virtuel crucial pour éviter fuites
✓ `std::vector<T*>` meilleur que tableaux statiques
✓ `std::unique_ptr` pour gestion automatique (RAII)

---

# ERREURS FRÉQUENTES À ÉVITER

❌ **Ne PAS** oublier `virtual` devant les méthodes à redéfinir
❌ **Ne PAS** passer par valeur (slicing → perte polymorphisme)
❌ **Ne PAS** oublier le destructeur virtuel dans la classe de base
❌ **Ne PAS** tenter d'instancier une classe abstraite
❌ **Ne PAS** utiliser un tableau d'objets pour une collection polymorphe
❌ **Ne PAS** oublier de libérer la mémoire (`delete`)
❌ **Ne PAS** changer la signature lors de la redéfinition

---

# SCHÉMA RÉCAPITULATIF COMPLET

```
POLYMORPHISME EN C++

┌─────────────────────────────────────┐
│   MÉTHODES VIRTUELLES               │
├─────────────────────────────────────┤
│ • virtual dans classe parent        │
│ • Liaison dynamique (exécution)     │
│ • Même signature obligatoire        │
│ • Destructeur virtuel crucial       │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│   CLASSES ABSTRAITES                │
├─────────────────────────────────────┤
│ • virtual type method() = 0;        │
│ • Non instanciable                  │
│ • Pointeurs/références OK           │
│ • Factorisation + contrat           │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│   COLLECTIONS HÉTÉROGÈNES           │
├─────────────────────────────────────┤
│ • Tableau de POINTEURS              │
│ • Polymorphisme préservé            │
│ • Libération avec delete            │
│ • Mieux: std::vector + unique_ptr   │
└─────────────────────────────────────┘

EXEMPLE COMPLET:
Shape *shapes[3];                    // Déclaration
shapes[0] = new Circle(5);           // Allocation
shapes[1] = new Rectangle(3, 4);
shapes[2] = new Triangle(2, 3);

for(int i=0; i<3; i++)
    cout << shapes[i]->area();       // Polymorphisme!

for(int i=0; i<3; i++)
    delete shapes[i];                // Libération
```

---

# EXEMPLES DE CODE COMPLET

## Exemple 1 : Méthodes Virtuelles
```cpp
class Shape {
public:
    virtual double area() = 0;          // Méthode abstraite
    virtual ~Shape() { }                // Destructeur virtuel
};

class Circle : public Shape {
    double radius;
public:
    Circle(double r) : radius(r) { }
    double area() {                     // Implémentation
        return M_PI * radius * radius;
    }
};

int main() {
    Shape *s = new Circle(5);           // Polymorphisme
    cout << s->area() << endl;          // Appelle Circle::area()
    delete s;                           // Destruction complète
    return 0;
}
```

## Exemple 2 : Collection Hétérogène
```cpp
int main() {
    // Approche classique
    Shape *shapes[3];
    shapes[0] = new Circle(2);
    shapes[1] = new Rectangle(3, 4);
    shapes[2] = new Triangle(2, 3);

    for(int i = 0; i < 3; i++)
        cout << shapes[i]->area() << endl;

    for(int i = 0; i < 3; i++)
        delete shapes[i];

    // Approche moderne (C++11)
    std::vector<std::unique_ptr<Shape>> modern;
    modern.push_back(std::make_unique<Circle>(2));
    modern.push_back(std::make_unique<Rectangle>(3, 4));

    for(const auto& s : modern)
        cout << s->area() << endl;
    // Pas de delete nécessaire!

    return 0;
}
```

---

**Bon courage pour le QCM ! 🎯**
