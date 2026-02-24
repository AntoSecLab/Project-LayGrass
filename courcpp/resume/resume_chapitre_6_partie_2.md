# Chapitre 6 - Partie 2 : Classes Abstraites (Abstract Classes)

## Objectifs d'apprentissage
- Savoir implémenter une classe abstraite
- Comprendre la notion de méthode abstraite (pure virtual)
- Distinguer classe abstraite et interface
- Utiliser correctement les classes abstraites avec le polymorphisme

---

## 1. Rappels et définitions

### 1.1 Qu'est-ce qu'une classe abstraite ?
**Définition** : Une classe contenant au moins une **méthode abstraite** (méthode non implémentée)

### Caractéristiques principales
1. **Ne peut PAS être instanciée** directement
2. **Utilisée pour factoriser** des méthodes et attributs communs
3. Les **classes enfants** doivent implémenter les méthodes abstraites
4. Si une classe enfant n'implémente pas toutes les méthodes abstraites, elle reste abstraite

---

## 2. Syntaxe d'une méthode abstraite

### 2.1 Déclaration
```cpp
virtual type methodName( ... ) = 0;
```

**Éléments clés** :
- `virtual` : indique que c'est une méthode virtuelle
- `= 0` : indique que c'est une méthode **pure** (abstraite)
- Pas de corps de fonction (pas d'implémentation)

### 2.2 Exemple : Classe Shape
```cpp
class Shape {
public:
    virtual double area(void) = 0;      // Méthode abstraite
    virtual double perimeter(void) = 0; // Méthode abstraite
};
```

**Analyse** :
- `Shape` est une classe abstraite (contient des méthodes abstraites)
- Impossible de calculer l'aire d'une "forme" générique
- Les classes dérivées (Rectangle, Circle, etc.) doivent implémenter ces méthodes

---

## 3. Hiérarchie de classes avec abstraites

### 3.1 Exemple complet

```cpp
// Classe abstraite de base
class Shape {
public:
    virtual double area(void) = 0;
    virtual double perimeter(void) = 0;
};

// Classe concrète : Rectangle
class Rectangle : public Shape {
protected:
    double length, width;
public:
    Rectangle(double x = 0, double y = 0) {
        length = x; width = y;
    }
    double area(void) {  // Implémentation obligatoire
        return length * width;
    }
    double perimeter(void) {  // Implémentation obligatoire
        return 2 * (length + width);
    }
};

// Classe concrète : Circle
class Circle : public Shape {
protected:
    double radius;
public:
    Circle(double r = 0) {
        radius = r;
    }
    double area(void) {
        return radius * radius * M_PI;
    }
    double perimeter(void) {
        return 2 * radius * M_PI;
    }
};
```

### 3.2 Schéma UML
```
┌─────────────────────┐
│      <<abstract>>   │
│        Shape        │
├─────────────────────┤
│ +area() : double    │
│ +perimeter() : double│
└──────────┬──────────┘
           │
      ┌────┴────┬─────────┐
      │         │         │
┌─────▼──┐  ┌───▼───┐  ┌─▼──────┐
│Rectangle│ │Circle │  │Rhombus │
├────────┤  ├───────┤  ├────────┤
│-length │  │-radius│  │-side   │
│-width  │  │       │  │-diagonal│
├────────┤  ├───────┤  ├────────┤
│+area() │  │+area()│  │+perim()│
│+perim()│  │+perim()│  └────────┘
└────────┘  └───────┘
```

---

## 4. Interface vs Classe abstraite

### 4.1 Qu'est-ce qu'une interface ?
**Définition** : Une classe qui contient **uniquement** des méthodes abstraites et **aucun attribut**

### Exemple : Shape comme interface
```cpp
class Shape {
public:
    virtual double area(void) = 0;
    virtual double perimeter(void) = 0;
};
```

**Notation UML** :
```
┌─────────────────────┐
│   <<Interface>>     │
│       Shape         │
├─────────────────────┤
│ +area() : double    │
│ +perimeter() : double│
└─────────────────────┘
```

### 4.2 Différence classe abstraite / interface

| Critère | Classe abstraite | Interface |
|---------|------------------|-----------|
| Méthodes abstraites | Au moins 1 | Toutes |
| Méthodes concrètes | Possibles | Aucune |
| Attributs | Possibles | Aucun |
| Usage | Factoriser code commun | Définir un contrat |

---

## 5. Propriétés importantes

### 5.1 Méthode abstraite = méthode virtuelle
Une méthode abstraite est un **cas particulier** de méthode virtuelle

**Conséquences** :
- Le polymorphisme s'applique automatiquement
- Les redéfinitions doivent avoir la **même signature**
- La liaison est **dynamique**

**Pourquoi ?** Sans polymorphisme, les classes abstraites n'auraient aucun intérêt !

### 5.2 Classes abstraites partiellement implémentées
```cpp
class Rhombus : public Shape {
protected:
    double side, diagonal;
public:
    Rhombus(double x = 0, double y = 0) {
        side = x;
        diagonal = y;
    }
    double perimeter(void) {  // Implémentée
        return 4 * side;
    }
    // area() NON implémentée → Rhombus reste abstraite!
};
```

**Règle** : Une classe reste abstraite tant qu'elle n'a pas implémenté **toutes** les méthodes abstraites héritées

---

## 6. Utilisation des classes abstraites

### 6.1 Interdiction d'instanciation
```cpp
int main() {
    Shape s;  // ❌ ERREUR DE COMPILATION
    return 0;
}
```

**Message d'erreur** :
```
error: cannot declare variable 's' to be of abstract type 'Shape'
note: because the following virtual functions are pure within 'Shape':
note:     virtual double Shape::area()
note:     virtual double Shape::perimeter()
```

### 6.2 Utilisation avec des pointeurs
```cpp
int main() {
    Shape *s;  // ✅ OK : déclaration d'un pointeur

    s = new Circle(1);
    cout << "Perimeter: " << s->perimeter() << endl;  // 6.28319
    delete s;

    s = new Rectangle(3, 2);
    cout << "Area: " << s->area() << endl;  // 6
    delete s;

    return 0;
}
```

**Principe** : On peut déclarer des **pointeurs** ou **références** vers une classe abstraite, même si on ne peut pas l'instancier

### 6.3 Fonctions prenant une référence abstraite
```cpp
void displayInfo(Shape &shape) {
    cout << "Area: " << shape.area() << endl;
    cout << "Perimeter: " << shape.perimeter() << endl;
}

int main() {
    Rectangle rec(3, 2);
    Circle circ(1);

    displayInfo(rec);   // ✅ Polymorphisme
    displayInfo(circ);  // ✅ Polymorphisme

    return 0;
}
```

**Avantage** : Une seule fonction pour tous les types de formes !

---

## 7. Exemple pratique : Opérateurs logiques

### 7.1 Classe abstraite de base
```cpp
class BinaryLogicOperator {
protected:
    bool input1, input2;
public:
    BinaryLogicOperator(bool a = false, bool b = false) {
        input1 = a;
        input2 = b;
    }

    // Getters
    bool getInput1() const { return input1; }
    bool getInput2() const { return input2; }

    // Setters
    void setInput1(bool a) { input1 = a; }
    void setInput2(bool b) { input2 = b; }

    // Méthode abstraite
    virtual bool output() = 0;
};
```

### 7.2 Classes dérivées
```cpp
// Opérateur AND
class AND : public BinaryLogicOperator {
public:
    AND(bool a = false, bool b = false) : BinaryLogicOperator(a, b) {}

    bool output() {
        return input1 && input2;
    }
};

// Opérateur OR
class OR : public BinaryLogicOperator {
public:
    OR(bool a = false, bool b = false) : BinaryLogicOperator(a, b) {}

    bool output() {
        return input1 || input2;
    }
};

// Opérateur XOR
class XOR : public BinaryLogicOperator {
public:
    XOR(bool a = false, bool b = false) : BinaryLogicOperator(a, b) {}

    bool output() {
        return input1 != input2;
    }
};

// Opérateur NAND
class NAND : public BinaryLogicOperator {
public:
    NAND(bool a = false, bool b = false) : BinaryLogicOperator(a, b) {}

    bool output() {
        return !(input1 && input2);
    }
};

// Opérateur NOR
class NOR : public BinaryLogicOperator {
public:
    NOR(bool a = false, bool b = false) : BinaryLogicOperator(a, b) {}

    bool output() {
        return !(input1 || input2);
    }
};
```

### 7.3 Utilisation
```cpp
int main() {
    AND gate1(true, true);
    OR gate2(true, false);
    XOR gate3(true, true);

    cout << "AND(1,1) = " << gate1.output() << endl;  // 1
    cout << "OR(1,0) = " << gate2.output() << endl;   // 1
    cout << "XOR(1,1) = " << gate3.output() << endl;  // 0

    // Avec polymorphisme
    BinaryLogicOperator *op;
    op = new NAND(false, false);
    cout << "NAND(0,0) = " << op->output() << endl;   // 1
    delete op;

    return 0;
}
```

---

## 8. Points clés à retenir

### ✅ Définitions essentielles
1. **Classe abstraite** = contient au moins 1 méthode abstraite
2. **Méthode abstraite** = `virtual type method() = 0;`
3. **Interface** = classe abstraite avec uniquement des méthodes abstraites

### 📋 Règles d'utilisation
1. **Impossible d'instancier** une classe abstraite
2. **Possible de déclarer** des pointeurs/références
3. **Les classes enfants doivent implémenter** toutes les méthodes abstraites
4. **Polymorphisme automatique** sur les méthodes abstraites

### ⚠️ Pièges à éviter
- Oublier le `= 0` → méthode virtuelle mais pas abstraite
- Ne pas implémenter toutes les méthodes abstraites → classe enfant reste abstraite
- Changer la signature dans la redéfinition → pas de polymorphisme

### 💡 Bonnes pratiques
1. **Utiliser des classes abstraites** pour factoriser le code commun
2. **Utiliser des interfaces** pour définir des contrats
3. **Toujours déclarer le destructeur virtuel** dans les classes abstraites
4. **Privilégier les références/pointeurs** pour bénéficier du polymorphisme

---

## 9. Schéma récapitulatif

```
CLASSE ABSTRAITE
├─ Au moins 1 méthode abstraite (= 0)
├─ Peut avoir des méthodes concrètes
├─ Peut avoir des attributs
├─ Ne peut pas être instanciée
└─ Sert de base pour le polymorphisme

INTERFACE (cas particulier)
├─ Que des méthodes abstraites
├─ Aucun attribut
└─ Définit un contrat

CLASSE CONCRÈTE
├─ Hérite d'une classe abstraite
├─ Implémente TOUTES les méthodes abstraites
└─ Peut être instanciée
```

---

## Vocabulaire technique
- **Abstract class** : Classe abstraite
- **Pure virtual function** : Fonction virtuelle pure (= méthode abstraite)
- **Interface** : Interface
- **Concrete class** : Classe concrète
- **Instantiation** : Instanciation
- **Contract** : Contrat (défini par une interface)
