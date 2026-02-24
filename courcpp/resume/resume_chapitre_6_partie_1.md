# Chapitre 6 - Partie 1 : Méthodes Virtuelles (Virtual Methods)

## Objectifs d'apprentissage
- Comprendre comment implémenter le polymorphisme en utilisant les méthodes virtuelles
- Maîtriser l'utilisation du mot-clé `virtual`
- Comprendre la différence entre liaison statique et dynamique

---

## 1. Origine du problème

### 1.1 Comportement par défaut en C++
**Point clé** : Par défaut, les méthodes ne sont PAS polymorphes en C++ (contrairement à Java ou Python)

### Exemple du problème
```cpp
class Rectangle {
protected:
    double length, width;
public:
    Rectangle(double x = 0, double y = 0) {
        length = x; width = y;
    }
    double area(void) {
        return length * width;
    }
    double paint(void) {
        return 3 * area();  // 3 pots par unité de surface
    }
};

class Box : public Rectangle {
protected:
    double height;
public:
    Box(double x, double y, double z) : Rectangle(x, y) {
        height = z;
    }
    double area(void) {
        return (2 * length * width) + (2 * height * width) + (2 * length * height);
    }
};
```

### Problème constaté
```cpp
int main() {
    Rectangle rec(2, 3);
    Box box(2, 3, 4);
    cout << "Buckets: " << rec.paint() << endl;  // Correct: 18
    cout << "Buckets: " << box.paint() << endl;  // INCORRECT: 18 (devrait être 156)
    return 0;
}
```

**Pourquoi ?**
- La méthode `paint()` est dans la classe `Rectangle`
- Même appelée par un objet `Box`, elle utilise la méthode `area()` de `Rectangle`
- La liaison est **statique** (déterminée à la compilation)

### Schéma du problème
- **Attendu** : box.paint() → box.area() → surface complète de la boîte
- **Réalité** : box.paint() → Rectangle::area() → surface rectangle uniquement

---

## 2. La solution : Les méthodes virtuelles

### 2.1 Le mot-clé `virtual`
```cpp
class Rectangle {
protected:
    double length, width;
public:
    Rectangle(double x = 0, double y = 0) {
        length = x; width = y;
    }
    virtual double area(void) {  // ← MOT-CLÉ VIRTUAL
        return length * width;
    }
    double paint(void) {
        return 3 * area();
    }
};
```

### 2.2 Effet du virtual
Le mot-clé `virtual` indique au compilateur :
- La méthode doit faire l'objet d'une **liaison dynamique** (dynamic link-editing)
- Le choix de la méthode à utiliser se fait **à l'exécution**
- Le choix dépend du **type réel de l'objet**, pas du type du pointeur/référence

### 2.3 Résultat avec virtual
```cpp
int main() {
    Rectangle rec(2, 3);
    Box box(2, 3, 4);
    cout << "Buckets: " << rec.paint() << endl;  // 18
    cout << "Buckets: " << box.paint() << endl;  // 156 ✓ CORRECT!
    return 0;
}
```

---

## 3. Règles d'utilisation

### 3.1 Placement du mot-clé virtual
✅ **À FAIRE :**
- Mettre `virtual` devant la signature de la méthode dans la **classe parent**
- Seulement dans la déclaration (fichier .h), pas dans l'implémentation (.cpp)

❌ **À NE PAS FAIRE :**
- Répéter `virtual` dans les classes enfants (automatiquement virtual)
- Mettre `virtual` dans l'implémentation de la méthode

### 3.2 Contrainte importante
**Les redéfinitions doivent avoir la MÊME SIGNATURE**
- Même nom de méthode
- Mêmes paramètres (type et nombre)
- Même type de retour
- C'est une **condition nécessaire** pour le polymorphisme

---

## 4. Applications pratiques

### 4.1 Fonctions externes avec références
```cpp
// Fonction qui prend une référence à Rectangle
double paint(Rectangle &r) {
    return 3 * r.area();
}

int main() {
    Rectangle rec(2, 3);
    Box box(2, 3, 4);
    cout << "Buckets: " << paint(rec) << endl;  // 18
    cout << "Buckets: " << paint(box) << endl;  // 156 ✓
    return 0;
}
```

**Important** : Utiliser un passage par **référence** (ou pointeur), pas par valeur
- Passage par valeur → copie → perte du polymorphisme
- Passage par référence → polymorphisme conservé

### 4.2 Pointeurs polymorphes
```cpp
int main() {
    Rectangle *rec;
    rec = new Rectangle(2, 3);
    cout << "Area: " << rec->area() << endl;  // 6
    delete rec;

    rec = new Box(2, 3, 4);
    cout << "Area: " << rec->area() << endl;  // 52 ✓
    delete rec;
    return 0;
}
```

**Principe** : Le choix de la méthode se fait selon la **nature réelle de l'objet**, pas selon le type du pointeur

---

## 5. Destructeurs virtuels

### 5.1 Problème avec les destructeurs non-virtuels
```cpp
int main() {
    Rectangle *rec;
    rec = new Box(2, 3, 4);
    delete rec;  // ⚠️ PROBLÈME!
    return 0;
}
```

**Problème** :
- `delete` appelle le destructeur de `Rectangle` (type du pointeur)
- Seule la partie `Rectangle` est détruite
- La partie `Box` reste en mémoire → **fuite mémoire**

### 5.2 Solution : Destructeur virtuel
```cpp
class Rectangle {
public:
    virtual ~Rectangle() { }  // ← Destructeur virtuel
};
```

**Effet** :
- Polymorphisme appliqué au destructeur
- Le destructeur correspondant à la **classe réelle** est appelé
- Destruction complète de l'objet

### 5.3 Cas particulier
**C'est le SEUL cas où le polymorphisme fonctionne avec des noms de méthodes différents**
- Les destructeurs ont forcément le nom de leur classe
- `~Rectangle()` et `~Box()` sont considérés comme polymorphes

---

## 6. Points clés à retenir

### ✅ Essentiels
1. **En C++, les méthodes ne sont PAS polymorphes par défaut** (liaison statique)
2. **Le mot-clé `virtual`** active le polymorphisme (liaison dynamique)
3. **Mettre `virtual` uniquement dans la classe parent**, dans la déclaration
4. **Les redéfinitions doivent avoir la même signature**
5. **Utiliser des références ou pointeurs** pour bénéficier du polymorphisme
6. **Toujours déclarer le destructeur virtuel** dans les classes de base

### 📋 Syntaxe
```cpp
// Déclaration (fichier .h)
class Base {
public:
    virtual returnType methodName(params);
    virtual ~Base();  // Destructeur virtuel
};

// PAS de virtual dans l'implémentation (.cpp)
returnType Base::methodName(params) {
    // implémentation
}
```

### ⚠️ Pièges à éviter
- Oublier `virtual` → pas de polymorphisme
- Changer la signature dans la classe enfant → pas de polymorphisme
- Passer par valeur au lieu de par référence → perte du polymorphisme
- Oublier le destructeur virtuel → fuites mémoire

---

## 7. Schéma récapitulatif

```
SANS virtual (liaison statique):
Rectangle *ptr → Box object
ptr->area() → TOUJOURS Rectangle::area()

AVEC virtual (liaison dynamique):
Rectangle *ptr → Box object
ptr->area() → Box::area() ✓

Rectangle *ptr → Rectangle object
ptr->area() → Rectangle::area() ✓
```

---

## Vocabulaire technique
- **Virtual method** : Méthode virtuelle
- **Static binding** : Liaison statique (à la compilation)
- **Dynamic binding** : Liaison dynamique (à l'exécution)
- **Polymorphism** : Polymorphisme
- **Override** : Redéfinir/surcharger
- **Base class** : Classe de base/parent
- **Derived class** : Classe dérivée/enfant
