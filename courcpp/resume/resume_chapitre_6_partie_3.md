# Chapitre 6 - Partie 3 : Collections d'Objets (Collections of Objects)

## Objectifs d'apprentissage
- Savoir définir et gérer une collection hétérogène d'objets
- Comprendre l'utilisation des tableaux de pointeurs pour le polymorphisme
- Maîtriser la manipulation de collections polymorphes

---

## 1. Principe des collections hétérogènes

### 1.1 Qu'est-ce qu'une collection hétérogène ?
**Définition** : Ensemble d'objets qui :
- **Héritent tous d'une classe commune** (classe de base)
- **Ne sont pas forcément de la même classe** (peuvent être de classes dérivées différentes)
- Peuvent être manipulés de manière **polymorphe**

### 1.2 Intérêt principal
**L'un des grands intérêts du polymorphisme** : pouvoir constituer et gérer des collections d'objets hétérogènes

### Exemple conceptuel
```
Collection de formes géométriques:
- 2 rectangles
- 1 cercle
- 3 losanges

Tous héritent de Shape → peuvent être dans la même collection
```

---

## 2. Pourquoi des tableaux de pointeurs ?

### 2.1 ❌ MAUVAISE approche : Tableau d'objets
```cpp
Shape drawing[4];  // ❌ ERREUR si Shape est abstraite
                   // ❌ PERD le polymorphisme si Shape est concrète
```

**Deux problèmes** :
1. **Si la classe de base est abstraite** → impossible (classe abstraite non instanciable)
2. **Si la classe de base est concrète** → perte du polymorphisme (slicing)

### 2.2 ✅ BONNE approche : Tableau de pointeurs
```cpp
Shape *drawing[4];  // ✅ OK : tableau de pointeurs vers Shape
```

**Avantages** :
- Fonctionne même si `Shape` est abstraite
- Chaque élément peut pointer vers un objet d'une classe différente
- Le polymorphisme est préservé

---

## 3. Création d'une collection

### 3.1 Déclaration et allocation
```cpp
int main() {
    // Déclaration du tableau de pointeurs
    Shape *drawing[4];

    // Allocation avec différents types d'objets
    drawing[0] = new Circle(2);
    drawing[1] = new Rectangle(3, 4);
    drawing[2] = new Rhombus(2);
    drawing[3] = new Rhombus(5);

    // Utilisation (polymorphisme en action!)
    double ink = 0;
    for(int k = 0; k < 4; k++) {
        ink += drawing[k]->perimeter();
    }

    cout << "Amount of ink: " << ink << endl;

    // Libération de la mémoire
    for(int k = 0; k < 4; k++) {
        delete drawing[k];
    }

    return 0;
}
```

**Résultat** : `Amount of ink: 54.5664`

### 3.2 Analyse du code

#### Allocation dynamique
```cpp
drawing[0] = new Circle(2);
// drawing[0] est un Shape* qui pointe vers un Circle
```

**Important** :
- Type du pointeur : `Shape*`
- Type de l'objet pointé : `Circle`
- Le polymorphisme fonctionne grâce à cette différence

#### Utilisation polymorphe
```cpp
drawing[k]->perimeter()
```

**Comportement** :
- Si `drawing[k]` pointe vers un `Circle` → appelle `Circle::perimeter()`
- Si `drawing[k]` pointe vers un `Rectangle` → appelle `Rectangle::perimeter()`
- Le choix se fait **à l'exécution** selon la nature réelle de l'objet

---

## 4. Exemple complet avec formes géométriques

### 4.1 Code complet
```cpp
#include <iostream>
#include <cmath>
using namespace std;

// Classe abstraite de base
class Shape {
public:
    virtual double area() = 0;
    virtual double perimeter() = 0;
    virtual ~Shape() {}  // Destructeur virtuel important!
};

// Rectangle
class Rectangle : public Shape {
protected:
    double length, width;
public:
    Rectangle(double x = 0, double y = 0) : length(x), width(y) {}

    double area() {
        return length * width;
    }

    double perimeter() {
        return 2 * (length + width);
    }
};

// Circle
class Circle : public Shape {
protected:
    double radius;
public:
    Circle(double r = 0) : radius(r) {}

    double area() {
        return M_PI * radius * radius;
    }

    double perimeter() {
        return 2 * M_PI * radius;
    }
};

// Rhombus
class Rhombus : public Shape {
protected:
    double side, diagonal;
public:
    Rhombus(double s = 0, double d = 0) : side(s), diagonal(d) {}

    double area() {
        return side * diagonal / 2;
    }

    double perimeter() {
        return 4 * side;
    }
};

int main() {
    // Collection hétérogène
    const int N = 5;
    Shape *shapes[N];

    shapes[0] = new Circle(2.5);
    shapes[1] = new Rectangle(3, 4);
    shapes[2] = new Rhombus(5, 6);
    shapes[3] = new Circle(1);
    shapes[4] = new Rectangle(2, 2);

    // Calcul des surfaces totales
    double totalArea = 0;
    double totalPerimeter = 0;

    for(int i = 0; i < N; i++) {
        totalArea += shapes[i]->area();
        totalPerimeter += shapes[i]->perimeter();

        // Affichage
        cout << "Shape " << i << " - ";
        cout << "Area: " << shapes[i]->area() << ", ";
        cout << "Perimeter: " << shapes[i]->perimeter() << endl;
    }

    cout << "\nTotal Area: " << totalArea << endl;
    cout << "Total Perimeter: " << totalPerimeter << endl;

    // Libération
    for(int i = 0; i < N; i++) {
        delete shapes[i];
    }

    return 0;
}
```

### 4.2 Sortie attendue
```
Shape 0 - Area: 19.635, Perimeter: 15.708
Shape 1 - Area: 12, Perimeter: 14
Shape 2 - Area: 15, Perimeter: 20
Shape 3 - Area: 3.14159, Perimeter: 6.28319
Shape 4 - Area: 4, Perimeter: 8

Total Area: 53.7766
Total Perimeter: 63.9912
```

---

## 5. Limites des tableaux statiques

### 5.1 Problème de rigidité
```cpp
Shape *drawing[4];  // Taille FIXE à 4 éléments
```

**Inconvénients** :
- Nombre d'objets **fixé à la compilation**
- Impossible d'ajouter ou retirer des éléments dynamiquement
- Peu flexible pour des applications réelles

### 5.2 Solution : Structures de données dynamiques
**En pratique, on préfère utiliser** :
- **Listes** (`std::list`, `std::vector`)
- **Piles** (`std::stack`)
- **Files** (`std::queue`)

### Exemple avec `std::vector`
```cpp
#include <vector>

int main() {
    std::vector<Shape*> shapes;

    // Ajout dynamique
    shapes.push_back(new Circle(2));
    shapes.push_back(new Rectangle(3, 4));
    shapes.push_back(new Circle(1));

    // Utilisation
    for(size_t i = 0; i < shapes.size(); i++) {
        cout << "Area: " << shapes[i]->area() << endl;
    }

    // Ou avec itérateur
    for(auto shape : shapes) {
        cout << "Perimeter: " << shape->perimeter() << endl;
    }

    // Libération
    for(auto shape : shapes) {
        delete shape;
    }
    shapes.clear();

    return 0;
}
```

**Avantages** :
- Taille **dynamique**
- Ajout/suppression facile
- Gestion mémoire plus sûre (ou utiliser `std::unique_ptr`)

---

## 6. Version moderne avec pointeurs intelligents

### 6.1 Code avec `std::unique_ptr`
```cpp
#include <vector>
#include <memory>

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;

    // Ajout (pas besoin de delete!)
    shapes.push_back(std::make_unique<Circle>(2));
    shapes.push_back(std::make_unique<Rectangle>(3, 4));
    shapes.push_back(std::make_unique<Rhombus>(5, 6));

    // Utilisation
    for(const auto& shape : shapes) {
        cout << "Area: " << shape->area() << endl;
        cout << "Perimeter: " << shape->perimeter() << endl;
    }

    // PAS besoin de delete! Gestion automatique
    return 0;
}
```

**Avantages** :
- **Pas de fuite mémoire** (libération automatique)
- **Code plus sûr** (RAII)
- **Plus moderne** (C++11 et ultérieur)

---

## 7. Exemple pratique : Opérateurs logiques

### 7.1 Collection d'opérateurs
```cpp
int main() {
    const int N = 5;
    BinaryLogicOperator *gates[N];

    gates[0] = new AND(true, true);
    gates[1] = new OR(true, false);
    gates[2] = new XOR(false, false);
    gates[3] = new NAND(true, true);
    gates[4] = new NOR(false, true);

    // Test de tous les opérateurs
    cout << "Gate outputs:" << endl;
    for(int i = 0; i < N; i++) {
        cout << "Gate " << i << ": " << gates[i]->output() << endl;
    }

    // Modification des entrées
    for(int i = 0; i < N; i++) {
        gates[i]->setInput1(false);
        gates[i]->setInput2(true);
    }

    cout << "\nAfter changing inputs to (0,1):" << endl;
    for(int i = 0; i < N; i++) {
        cout << "Gate " << i << ": " << gates[i]->output() << endl;
    }

    // Libération
    for(int i = 0; i < N; i++) {
        delete gates[i];
    }

    return 0;
}
```

### 7.2 Sortie
```
Gate outputs:
Gate 0: 1   (AND)
Gate 1: 1   (OR)
Gate 2: 0   (XOR)
Gate 3: 0   (NAND)
Gate 4: 0   (NOR)

After changing inputs to (0,1):
Gate 0: 0   (AND)
Gate 1: 1   (OR)
Gate 2: 1   (XOR)
Gate 3: 1   (NAND)
Gate 4: 0   (NOR)
```

---

## 8. Gestion de la mémoire

### 8.1 ⚠️ Importance du destructeur virtuel
```cpp
class Shape {
public:
    virtual ~Shape() {}  // ← CRUCIAL!
};
```

**Pourquoi ?**
```cpp
Shape *s = new Circle(5);
delete s;  // Sans destructeur virtuel → fuite mémoire!
```

### 8.2 Libération correcte
```cpp
// Avec tableaux
for(int i = 0; i < N; i++) {
    delete shapes[i];  // Appelle le destructeur approprié
}

// Avec vector
for(auto shape : shapes) {
    delete shape;
}
shapes.clear();

// Ou mieux : avec unique_ptr (automatique)
// Pas besoin de delete!
```

---

## 9. Fonctions génériques sur collections

### 9.1 Calculer la surface totale
```cpp
double totalArea(Shape **shapes, int n) {
    double total = 0;
    for(int i = 0; i < n; i++) {
        total += shapes[i]->area();
    }
    return total;
}

// Utilisation
double area = totalArea(drawing, 4);
```

### 9.2 Afficher les informations
```cpp
void displayShapeInfo(Shape *shape) {
    cout << "Area: " << shape->area() << endl;
    cout << "Perimeter: " << shape->perimeter() << endl;
}

void displayAllShapes(Shape **shapes, int n) {
    for(int i = 0; i < n; i++) {
        cout << "Shape " << i << ":" << endl;
        displayShapeInfo(shapes[i]);
        cout << endl;
    }
}
```

### 9.3 Trouver la forme avec la plus grande surface
```cpp
Shape* findLargestArea(Shape **shapes, int n) {
    if(n == 0) return nullptr;

    Shape *largest = shapes[0];
    double maxArea = shapes[0]->area();

    for(int i = 1; i < n; i++) {
        double currentArea = shapes[i]->area();
        if(currentArea > maxArea) {
            maxArea = currentArea;
            largest = shapes[i];
        }
    }

    return largest;
}
```

---

## 10. Points clés à retenir

### ✅ Principes essentiels
1. **Collections hétérogènes** = objets de classes différentes mais avec classe de base commune
2. **Utiliser des tableaux de POINTEURS**, pas d'objets
3. **Le polymorphisme est préservé** avec les pointeurs
4. **Destructeur virtuel obligatoire** pour éviter les fuites mémoire

### 📋 Syntaxe de base
```cpp
// Déclaration
BaseClass *collection[SIZE];

// Allocation
collection[i] = new DerivedClass(...);

// Utilisation (polymorphisme)
collection[i]->virtualMethod();

// Libération
delete collection[i];
```

### ⚠️ Pièges à éviter
- Tableau d'objets au lieu de pointeurs → perte du polymorphisme
- Oublier le destructeur virtuel → fuites mémoire
- Oublier de libérer la mémoire → fuites mémoire
- Taille fixe des tableaux → préférer std::vector

### 💡 Bonnes pratiques
1. **Préférer `std::vector<T*>`** aux tableaux statiques
2. **Utiliser `std::unique_ptr`** pour la gestion automatique de la mémoire
3. **Toujours déclarer le destructeur virtuel** dans la classe de base
4. **Créer des fonctions génériques** qui travaillent sur la classe de base
5. **Libérer systématiquement** la mémoire allouée

---

## 11. Comparaison des approches

### 11.1 Tableau statique (C style)
```cpp
Shape *shapes[10];  // Taille fixe
shapes[0] = new Circle(1);
delete shapes[0];
```
**Avantages** : Simple
**Inconvénients** : Taille fixe, gestion manuelle

### 11.2 Vector avec pointeurs bruts
```cpp
std::vector<Shape*> shapes;
shapes.push_back(new Circle(1));
for(auto s : shapes) delete s;
```
**Avantages** : Taille dynamique
**Inconvénients** : Gestion manuelle de la mémoire

### 11.3 Vector avec unique_ptr (C++11)
```cpp
std::vector<std::unique_ptr<Shape>> shapes;
shapes.push_back(std::make_unique<Circle>(1));
// Pas de delete nécessaire!
```
**Avantages** : Taille dynamique + gestion automatique
**Inconvénients** : Syntaxe un peu plus complexe

---

## 12. Schéma récapitulatif

```
COLLECTION HÉTÉROGÈNE

┌─────────────────────────────────────┐
│  Shape *collection[4]               │
├─────────────────────────────────────┤
│  [0] → Circle (radius=2)            │
│  [1] → Rectangle (l=3, w=4)         │
│  [2] → Rhombus (s=5, d=6)           │
│  [3] → Circle (radius=1)            │
└─────────────────────────────────────┘

collection[i]->area() → Polymorphisme!
- Si Circle → π*r²
- Si Rectangle → l*w
- Si Rhombus → s*d/2
```

---

## Vocabulaire technique
- **Heterogeneous collection** : Collection hétérogène
- **Array of pointers** : Tableau de pointeurs
- **Dynamic allocation** : Allocation dynamique
- **Memory leak** : Fuite mémoire
- **Smart pointer** : Pointeur intelligent
- **RAII** : Resource Acquisition Is Initialization
