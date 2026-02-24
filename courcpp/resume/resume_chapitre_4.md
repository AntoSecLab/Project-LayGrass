# Résumé Chapitre 4 : Surcharge d'Opérateurs (Operator Overloading)

## Table des matières
1. [Principes de la surcharge](#1-principes)
2. [Opérateurs unaires](#2-opérateurs-unaires)
3. [Opérateurs binaires](#3-opérateurs-binaires)
4. [Cas spéciaux](#4-cas-spéciaux)
5. [Checklist](#checklist)

---

# 1. Principes

## Pourquoi surcharger les opérateurs ?

**Objectif :** Utiliser les opérateurs standards (+, -, *, ==, etc.) avec nos propres classes

```cpp
// Sans surcharge
Complex c1(1, 2), c2(3, 4);
Complex c3 = c1.add(c2);  // Lourd et peu naturel

// Avec surcharge
Complex c3 = c1 + c2;     // Naturel et élégant !
```

**Avantages :**
- Code élégant et lisible
- Syntaxe naturelle (comme avec les types de base)
- Maintient la fonctionnalité du code

**Utilité :**
- Principalement pour les classes mathématiques (Complex, Vector, Matrix, etc.)
- Difficile de définir une addition entre deux objets Car par exemple

---

## Deux méthodes de surcharge

### Surcharge INTERNE (méthode de classe)

L'opérateur est une méthode de la classe

```cpp
class Complex {
    double a, b;
public:
    Complex operator+(const Complex &c);  // Déclaration
};

// Implémentation
Complex Complex::operator+(const Complex &c) {
    return Complex(a + c.a, b + c.b);
}

// Utilisation
Complex z1(1, 2), z2(3, 4);
Complex z3 = z1 + z2;  // Équivalent à : z1.operator+(z2)
```

### Surcharge EXTERNE (fonction friend)

L'opérateur est une fonction externe avec accès aux membres privés

```cpp
class Complex {
    double a, b;
public:
    friend Complex operator+(const Complex &c1, const Complex &c2);
};

// Implémentation (pas de ::)
Complex operator+(const Complex &c1, const Complex &c2) {
    return Complex(c1.a + c2.a, c1.b + c2.b);
}

// Utilisation
Complex z3 = z1 + z2;  // Équivalent à : operator+(z1, z2)
```

---

## Restrictions importantes

❌ **IMPOSSIBLE de :**
- Changer le nombre d'opérandes d'un opérateur
- Modifier les règles de priorité ou d'associativité
- Créer de nouveaux opérateurs
- Surcharger : `::`, `.`, `sizeof`, `?:`, `.*`

✅ **OBLIGATOIRE :**
- Au moins un opérande doit être un objet de classe (pour ne pas affecter les types de base)

---

## Mot-clé operator

```cpp
// Syntaxe générale
type operator♦(paramètres);

// Exemples
Complex operator-();              // Opérateur unaire -
Complex operator+(const Complex&); // Opérateur binaire +
bool operator==(const Complex&);   // Opérateur de comparaison
```

---

# 2. Opérateurs Unaires

## Syntaxe générale

Un opérateur unaire s'applique à **un seul** objet

### Surcharge INTERNE
```cpp
// Signature
type operator♦();

// Appel
objectName.operator♦()  // ou simplement  ♦objectName
```

### Surcharge EXTERNE
```cpp
// Signature
friend type operator♦(ClassName objectName);

// Appel
operator♦(objectName)  // ou simplement  ♦objectName
```

---

## Opérateur "-" (opposé)

### Surcharge interne

```cpp
// .hpp
class Complex {
    double a, b;
public:
    Complex operator-();
};

// .cpp
Complex Complex::operator-() {
    return Complex(-a, -b);
}

// Utilisation
Complex z(1, -3);
Complex zz = -z;  // zz = Complex(-1, 3)
```

### Surcharge externe

```cpp
// .hpp
class Complex {
    double a, b;
public:
    friend Complex operator-(const Complex &c);
};

// .cpp
Complex operator-(const Complex &c) {
    return Complex(-c.a, -c.b);
}
```

**Conseil :** Préférer la surcharge **interne** pour les opérateurs unaires

---

## Opérateurs "++" et "--"

**Problème :** Comment différencier préfixe `++i` et suffixe `i++` ?

**Solution :** Paramètre fictif `int` pour la version suffixe

### Version PRÉFIXE (++i)

Incrémente puis retourne la valeur

```cpp
// .hpp
class Complex {
public:
    Complex& operator++(void);  // Pas de paramètre
};

// .cpp
Complex& Complex::operator++(void) {
    ++a;           // Incrémenter d'abord
    return *this;  // Retourner l'objet modifié
}

// Utilisation
Complex z(1, -3);
Complex zz = ++z;  // z devient (2, -3), zz = (2, -3)
```

### Version SUFFIXE (i++)

Retourne la valeur puis incrémente

```cpp
// .hpp
class Complex {
public:
    Complex operator++(int k);  // Paramètre fictif int
};

// .cpp
Complex Complex::operator++(int k) {
    Complex c(a, b);  // Sauvegarder la valeur actuelle
    a++;              // Incrémenter
    return c;         // Retourner l'ancienne valeur
}

// Utilisation
Complex z(1, -3);
Complex zz = z++;  // zz = (1, -3), puis z devient (2, -3)
```

**Appel explicite :**
```cpp
Complex zz = ++z;      // z.operator++()
Complex zz = z++;      // z.operator++(666)  // N'importe quel int
```

### Version externe préfixe

```cpp
// .hpp
friend Complex& operator++(Complex &c);

// .cpp
Complex& operator++(Complex &c) {
    ++(c.a);
    return c;
}
```

### Version externe suffixe

```cpp
// .hpp
friend Complex operator++(Complex &c, int k);

// .cpp
Complex operator++(Complex &c, int k) {
    Complex c2(c.a, c.b);
    (c.a)++;
    return c2;
}
```

---

# 3. Opérateurs Binaires

## Syntaxe générale

Un opérateur binaire s'applique à **deux** objets

### Surcharge INTERNE
```cpp
// Signature
type operator♦(type para);

// Appel
objectName1.operator♦(objectName2)  // ou  objectName1 ♦ objectName2
```

### Surcharge EXTERNE
```cpp
// Signature
friend type operator♦(type para1, type para2);

// Appel
operator♦(objectName1, objectName2)  // ou  objectName1 ♦ objectName2
```

---

## Opérateurs arithmétiques : +, -, *, /

### Opérateur "+" (interne)

```cpp
// .hpp
class Complex {
public:
    Complex operator+(const Complex &c);
};

// .cpp
Complex Complex::operator+(const Complex &c) {
    return Complex(a + c.a, b + c.b);
}

// Utilisation
Complex z(1, -3), zz(2, 4);
Complex zzz = z + zz;  // Complex(3, 1)
```

### Opérateur "-" (externe)

```cpp
// .hpp
friend Complex operator-(const Complex &c, const Complex &d);

// .cpp
Complex operator-(const Complex &c, const Complex &d) {
    return Complex(c.a - d.a, c.b - d.b);
}

// Utilisation
Complex zzz = z - zz;  // Complex(-1, -7)
```

---

## Opérateurs composés : +=, -=, *=, /=

**Important :** Ces opérateurs **modifient** l'objet

### Opérateur "+=" (interne)

```cpp
// .hpp
class Complex {
public:
    Complex& operator+=(const Complex &c);
};

// .cpp
Complex& Complex::operator+=(const Complex &c) {
    a += c.a;
    b += c.b;
    return *this;  // Retourner l'objet pour chaînage
}

// Utilisation
Complex z(1, -3), zz(2, 4);
z += zz;  // z devient (3, 1)
```

### Opérateur "-=" (externe)

```cpp
// .hpp
friend Complex& operator-=(Complex &c, const Complex &d);

// .cpp
Complex& operator-=(Complex &c, const Complex &d) {
    c.a -= d.a;
    c.b -= d.b;
    return c;
}

// Utilisation
z -= zz;  // z devient (-1, -7)
```

**Attention au const :**
- Premier paramètre **sans const** (car modifié)
- Second paramètre **avec const** (pas modifié)

---

## Opérateurs de comparaison : ==, !=, <, >, <=, >=

### Opérateur "==" (interne)

```cpp
// .hpp
class Complex {
public:
    bool operator==(const Complex &c);
};

// .cpp
bool Complex::operator==(const Complex &c) {
    return (*this - c).modulusC() == 0;
}

// Utilisation
Complex z(1, -3), zz(1, -3), zzz(-1, 2);
cout << (z == zz);   // 1 (true)
cout << (z == zzz);  // 0 (false)
```

**Note :** Attention aux parenthèses pour la priorité des opérateurs !

```cpp
cout << (z == zz) << endl;  // ✅ Correct
cout << z == zz << endl;    // ❌ Erreur : équivalent à (cout << z) == zz
```

### Opérateur "!=" (externe)

```cpp
// .hpp
friend bool operator!=(const Complex &c, const Complex &d);

// .cpp
bool operator!=(const Complex &c, const Complex &d) {
    return (c - d).modulusC() != 0;
}

// Utilisation
cout << (z != zz);   // 0 (false)
cout << (z != zzz);  // 1 (true)
```

---

## Interne vs Externe : Quand utiliser quoi ?

### Préférer EXTERNE pour : +, -, *, /, ==, !=, <, >, <=, >=

**Raison :** Permet la conversion implicite des **deux** opérandes

```cpp
// Avec surcharge externe de "-"
Complex z(1, -3);
Complex zz = z - 3;  // ✅ OK : 3 converti en Complex(3, 0)
Complex zz = 5 - z;  // ✅ OK : 5 converti en Complex(5, 0)

// Avec surcharge interne de "-"
Complex zz = z - 3;  // ✅ OK : 3 converti en Complex(3, 0)
Complex zz = 5 - z;  // ❌ ERREUR : 5.operator-(z) n'existe pas !
```

**Explication :**
- Interne : `z - 3` → `z.operator-(3)` ✅
- Interne : `5 - z` → `5.operator-(z)` ❌ (int n'a pas cette méthode)
- Externe : `5 - z` → `operator-(5, z)` ✅ (5 converti en Complex)

### Préférer INTERNE pour : +=, -=, *=, /=

**Raison :** Ces opérateurs **modifient** l'objet

- L'opérande de gauche **doit** être un objet
- Seul l'opérande de droite peut être converti
- Cohérent avec la POO (données + fonctions dans la classe)

```cpp
Complex z(1, -3);
z += 5;   // ✅ Naturel : z.operator+=(5)
5 += z;   // ❌ Pas de sens : on ne peut pas modifier 5
```

---

## Exercice

**1. Surcharge externe de "*" pour Complex**

```cpp
// .hpp
friend Complex operator*(const Complex &c, const Complex &d);

// .cpp
Complex operator*(const Complex &c, const Complex &d) {
    // (a + ib) * (c + id) = (ac - bd) + i(ad + bc)
    return Complex(c.a * d.a - c.b * d.b,
                   c.a * d.b + c.b * d.a);
}
```

**2. Surcharge interne de "/=" pour Complex**

```cpp
// .hpp
Complex& operator/=(const Complex &c);

// .cpp
Complex& Complex::operator/=(const Complex &c) {
    // (a + ib) / (c + id) = [(a+ib)(c-id)] / (c² + d²)
    double diviseur = c.a * c.a + c.b * c.b;
    double newA = (a * c.a + b * c.b) / diviseur;
    double newB = (b * c.a - a * c.b) / diviseur;
    a = newA;
    b = newB;
    return *this;
}
```

---

# 4. Cas Spéciaux

## Opérateur "[]" (indexation)

**Utilité :** Accéder aux attributs par index

**⚠️ Uniquement en surcharge INTERNE**

```cpp
// .hpp
class Complex {
    double a, b;
public:
    double operator[](int k);
};

// .cpp
double Complex::operator[](int k) {
    if (k == 1) return a;
    if (k == 2) return b;
    return 0;  // Ou lever une exception
}

// Utilisation
Complex z(1, -3);
cout << "Real: " << z[1] << endl;       // 1
cout << "Imaginary: " << z[2] << endl;  // -3
```

---

## Opérateur "<<" (sortie)

**Utilité :** Afficher un objet avec `cout`

**⚠️ Uniquement en surcharge EXTERNE avec friend**

### Signature

```cpp
friend std::ostream& operator<<(std::ostream &flow, const ClassName &objectName);
```

### Implémentation pour Complex

```cpp
// .hpp
class Complex {
    double a, b;
public:
    friend std::ostream& operator<<(std::ostream &flow, const Complex &c);
};

// .cpp
std::ostream& operator<<(std::ostream &flow, const Complex &c) {
    flow << "Real: " << c.a << endl
         << "Imaginary: " << c.b << endl;
    return flow;  // Pour le chaînage
}

// Utilisation
Complex z(1, -3);
cout << z;  // Affiche : Real: 1
            //          Imaginary: -3
```

**Pourquoi retourner `flow` ?**

Pour permettre le chaînage :
```cpp
cout << z1 << z2 << z3;
```

---

## Opérateur ">>" (entrée)

**Utilité :** Saisir un objet avec `cin`

**⚠️ Uniquement en surcharge EXTERNE avec friend**

### Signature

```cpp
friend std::istream& operator>>(std::istream &flow, ClassName &objectName);
```

**⚠️ Attention :** Pas de `const` car l'objet est **modifié**

### Implémentation pour Complex

```cpp
// .hpp
class Complex {
    double a, b;
public:
    friend std::istream& operator>>(std::istream &flow, Complex &c);
};

// .cpp
std::istream& operator>>(std::istream &flow, Complex &c) {
    flow >> c.a >> c.b;
    return flow;  // Pour le chaînage
}

// Utilisation
Complex z;
cin >> z;  // Saisir la partie réelle puis imaginaire
z.display();
```

---

# CHECKLIST

## Principes

- [ ] Je comprends pourquoi surcharger les opérateurs
- [ ] Je connais la différence entre surcharge interne et externe
- [ ] Je sais utiliser le mot-clé `operator`
- [ ] Je connais les restrictions (nombre d'opérandes, priorité, etc.)
- [ ] Je sais quels opérateurs ne sont pas surchargeables

## Opérateurs unaires

- [ ] Je sais surcharger l'opérateur `-` (opposé)
- [ ] Je sais différencier préfixe `++i` et suffixe `i++`
- [ ] Je sais utiliser le paramètre fictif `int` pour la version suffixe
- [ ] Je sais quand retourner par référence (`&`)
- [ ] Je préfère la surcharge interne pour les opérateurs unaires

## Opérateurs binaires

- [ ] Je sais surcharger les opérateurs arithmétiques : `+`, `-`, `*`, `/`
- [ ] Je sais surcharger les opérateurs composés : `+=`, `-=`, `*=`, `/=`
- [ ] Je sais surcharger les opérateurs de comparaison : `==`, `!=`, `<`, `>`
- [ ] Je comprends pourquoi retourner `*this` pour les opérateurs composés
- [ ] Je préfère la surcharge externe pour +, -, *, /, ==, !=
- [ ] Je préfère la surcharge interne pour +=, -=, *=, /=
- [ ] Je sais gérer le `const` correctement

## Cas spéciaux

- [ ] Je sais surcharger l'opérateur `[]` (indexation)
- [ ] Je sais surcharger l'opérateur `<<` pour l'affichage
- [ ] Je sais surcharger l'opérateur `>>` pour la saisie
- [ ] Je sais que `[]`, `<<`, `>>` nécessitent `friend` (sauf `[]`)
- [ ] Je sais retourner le flux pour permettre le chaînage

## Concepts transversaux

- [ ] Je sais quand passer par référence constante (`const &`)
- [ ] Je sais quand retourner par référence (`&`)
- [ ] Je comprends l'importance du chaînage (retourner `*this` ou `flow`)
- [ ] Je sais gérer les parenthèses pour la priorité des opérateurs
- [ ] Je comprends la conversion implicite avec constructeurs à valeurs par défaut

---

# ERREURS FRÉQUENTES

## Paramètre fictif oublié

```cpp
// ❌ MAUVAIS : Impossible de différencier
Complex operator++();  // Préfixe
Complex operator++();  // Suffixe → même signature !

// ✅ BON
Complex& operator++();      // Préfixe
Complex operator++(int);    // Suffixe
```

## Ne pas retourner *this

```cpp
// ❌ MAUVAIS : Pas de chaînage
void operator+=(const Complex &c) {
    a += c.a;
    b += c.b;
}

// ✅ BON
Complex& operator+=(const Complex &c) {
    a += c.a;
    b += c.b;
    return *this;
}
```

## Oublier const dans la signature

```cpp
// ❌ MAUVAIS : L'objet peut être modifié
Complex operator+(Complex &c);

// ✅ BON : L'objet ne peut pas être modifié
Complex operator+(const Complex &c);
```

## Mauvais type de retour pour préfixe/suffixe

```cpp
// ❌ MAUVAIS
Complex operator++();       // Préfixe → devrait retourner Complex&
Complex& operator++(int);   // Suffixe → devrait retourner Complex

// ✅ BON
Complex& operator++();      // Préfixe retourne référence
Complex operator++(int);    // Suffixe retourne copie
```

## Oublier les parenthèses

```cpp
// ❌ MAUVAIS : Priorité incorrecte
cout << z == zz << endl;  // Évalué comme (cout << z) == zz

// ✅ BON
cout << (z == zz) << endl;
```

## Ne pas retourner le flux

```cpp
// ❌ MAUVAIS : Pas de chaînage
void operator<<(ostream &flow, const Complex &c) {
    flow << c.a << " + " << c.b << "i";
}

// ✅ BON
ostream& operator<<(ostream &flow, const Complex &c) {
    flow << c.a << " + " << c.b << "i";
    return flow;
}
```

---

# RÉSUMÉ RAPIDE

## Template opérateur unaire interne

```cpp
// .hpp
Type& operator♦();  // Préfixe
Type operator♦(int);  // Suffixe

// .cpp
Type& ClassName::operator♦() {
    // Modifier l'objet
    return *this;
}

Type ClassName::operator♦(int) {
    Type copy = *this;
    // Modifier l'objet
    return copy;
}
```

## Template opérateur binaire externe

```cpp
// .hpp
friend Type operator♦(const Type &a, const Type &b);

// .cpp
Type operator♦(const Type &a, const Type &b) {
    // Calculer et retourner nouveau objet
    return Type(...);
}
```

## Template opérateur composé interne

```cpp
// .hpp
Type& operator♦=(const Type &other);

// .cpp
Type& ClassName::operator♦=(const Type &other) {
    // Modifier l'objet
    return *this;
}
```

## Template opérateur de flux

```cpp
// .hpp
friend std::ostream& operator<<(std::ostream &flow, const Type &obj);
friend std::istream& operator>>(std::istream &flow, Type &obj);

// .cpp
std::ostream& operator<<(std::ostream &flow, const Type &obj) {
    flow << /* attributs */;
    return flow;
}

std::istream& operator>>(std::istream &flow, Type &obj) {
    flow >> /* attributs */;
    return flow;
}
```

---

# TABLEAU RÉCAPITULATIF

| Opérateur | Type | Interne/Externe | Signature |
|-----------|------|-----------------|-----------|
| `-` (opposé) | Unaire | Interne préféré | `Type operator-()` |
| `++` (préfixe) | Unaire | Interne préféré | `Type& operator++()` |
| `++` (suffixe) | Unaire | Interne préféré | `Type operator++(int)` |
| `+`, `-`, `*`, `/` | Binaire | Externe préféré | `friend Type operator+(const Type&, const Type&)` |
| `+=`, `-=`, `*=`, `/=` | Binaire | Interne préféré | `Type& operator+=(const Type&)` |
| `==`, `!=`, `<`, `>` | Binaire | Externe préféré | `friend bool operator==(const Type&, const Type&)` |
| `[]` | Binaire | **Interne obligatoire** | `RetType operator[](int)` |
| `<<` | Binaire | **Externe obligatoire** | `friend ostream& operator<<(ostream&, const Type&)` |
| `>>` | Binaire | **Externe obligatoire** | `friend istream& operator>>(istream&, Type&)` |

---

**Bonne révision ! 🔧**
