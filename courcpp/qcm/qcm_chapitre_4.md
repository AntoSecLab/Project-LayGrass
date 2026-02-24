# QCM Chapitre 4 : Surcharge d'Opérateurs

## Question 1 : Principe de base
Quel est l'objectif principal de la surcharge d'opérateurs ?

A) Créer de nouveaux opérateurs
B) Modifier la priorité des opérateurs existants
C) Utiliser les opérateurs standards avec nos propres classes
D) Remplacer les fonctions membres par des opérateurs

<details>
<summary>Réponse</summary>

**C) Utiliser les opérateurs standards avec nos propres classes**

La surcharge d'opérateurs permet d'utiliser des opérateurs comme +, -, *, == avec des objets de classes personnalisées, rendant le code plus naturel et lisible.
</details>

---

## Question 2 : Restrictions
Parmi les affirmations suivantes, laquelle est FAUSSE ?

A) On ne peut pas créer de nouveaux opérateurs
B) On ne peut pas modifier la priorité des opérateurs
C) On peut surcharger l'opérateur `.` (point)
D) Au moins un opérande doit être un objet de classe

<details>
<summary>Réponse</summary>

**C) On peut surcharger l'opérateur `.` (point)**

L'opérateur `.` fait partie des opérateurs qui ne peuvent PAS être surchargés, avec `::`, `sizeof`, `?:`, et `.*`
</details>

---

## Question 3 : Surcharge interne vs externe
Quelle est la signature correcte pour une surcharge INTERNE de l'opérateur `+` ?

A) `Complex operator+(Complex &c1, Complex &c2);`
B) `Complex operator+(const Complex &c);`
C) `friend Complex operator+(const Complex &c1, const Complex &c2);`
D) `Complex operator+(void);`

<details>
<summary>Réponse</summary>

**B) `Complex operator+(const Complex &c);`**

Pour une surcharge interne, l'opérateur est une méthode de la classe qui ne prend qu'un seul paramètre (l'opérande de droite), car l'opérande de gauche est l'objet courant (`this`).
</details>

---

## Question 4 : Opérateur préfixe vs suffixe
Comment différencier `++i` (préfixe) et `i++` (suffixe) dans la surcharge ?

A) Par le type de retour
B) Par le nom de la méthode
C) Par un paramètre fictif `int` pour la version suffixe
D) Impossible de différencier, une seule version existe

<details>
<summary>Réponse</summary>

**C) Par un paramètre fictif `int` pour la version suffixe**

- Préfixe : `Complex& operator++()`
- Suffixe : `Complex operator++(int)`

Le paramètre `int` est fictif (sa valeur n'est pas utilisée), il sert uniquement à différencier les deux versions.
</details>

---

## Question 5 : Type de retour préfixe
Quel type de retour doit avoir l'opérateur `++` en version PRÉFIXE ?

A) `void`
B) `Complex`
C) `Complex&`
D) `const Complex&`

<details>
<summary>Réponse</summary>

**C) `Complex&`**

L'opérateur préfixe `++i` incrémente puis retourne l'objet modifié. Il doit retourner une référence pour :
1. Permettre le chaînage : `++(++i)`
2. Éviter une copie inutile
3. Retourner l'objet lui-même (pas une copie)
</details>

---

## Question 6 : Type de retour suffixe
Quel type de retour doit avoir l'opérateur `++` en version SUFFIXE ?

A) `void`
B) `Complex`
C) `Complex&`
D) `const Complex`

<details>
<summary>Réponse</summary>

**B) `Complex`**

L'opérateur suffixe `i++` doit retourner l'ancienne valeur (avant incrémentation). On retourne donc une copie (pas une référence) car la valeur originale n'existe plus après l'incrémentation.
</details>

---

## Question 7 : Opérateurs composés
Quel type de retour doit avoir l'opérateur `+=` ?

A) `void`
B) `Complex`
C) `Complex&`
D) `const Complex&`

<details>
<summary>Réponse</summary>

**C) `Complex&`**

L'opérateur `+=` modifie l'objet et doit retourner `*this` par référence pour :
1. Permettre le chaînage : `a += b += c;`
2. Éviter une copie inutile
</details>

---

## Question 8 : Choix interne/externe
Pour quels opérateurs est-il préférable d'utiliser une surcharge EXTERNE ?

A) `+=`, `-=`, `*=`, `/=`
B) `[]`, `->`, `=`
C) `+`, `-`, `*`, `/`, `==`, `!=`
D) `++` (préfixe), `--` (préfixe)

<details>
<summary>Réponse</summary>

**C) `+`, `-`, `*`, `/`, `==`, `!=`**

La surcharge externe permet la conversion implicite des DEUX opérandes, ce qui est utile pour les opérateurs binaires symétriques. Par exemple, `5 + z` fonctionne avec une surcharge externe mais pas interne.
</details>

---

## Question 9 : Opérateur d'indexation
Quelle affirmation est VRAIE concernant l'opérateur `[]` ?

A) Il peut être surchargé en externe
B) Il doit obligatoirement être surchargé en interne
C) Il ne peut pas être surchargé
D) Il doit utiliser le mot-clé `friend`

<details>
<summary>Réponse</summary>

**B) Il doit obligatoirement être surchargé en interne**

L'opérateur `[]` fait partie des opérateurs qui DOIVENT être surchargés comme méthode de classe (surcharge interne uniquement).
</details>

---

## Question 10 : Opérateur de sortie
Quelle est la signature correcte pour surcharger l'opérateur `<<` ?

A) `ostream operator<<(ostream &flow, const Complex &c);`
B) `ostream& operator<<(ostream &flow, const Complex &c);`
C) `friend ostream& operator<<(ostream &flow, const Complex &c);`
D) `void operator<<(ostream &flow);`

<details>
<summary>Réponse</summary>

**C) `friend ostream& operator<<(ostream &flow, const Complex &c);`**

L'opérateur `<<` doit être :
1. Une fonction externe (friend)
2. Retourner `ostream&` pour permettre le chaînage : `cout << a << b;`
3. Prendre l'objet en référence constante
</details>

---

## Question 11 : Pourquoi friend pour << ?
Pourquoi l'opérateur `<<` doit-il être une fonction friend externe ?

A) Pour accéder aux membres privés
B) Parce que l'opérande de gauche est `ostream`, pas notre classe
C) Pour permettre le chaînage
D) Pour éviter les copies

<details>
<summary>Réponse</summary>

**B) Parce que l'opérande de gauche est `ostream`, pas notre classe**

Avec `cout << obj`, l'opérande de gauche est un `ostream`. Si on faisait une surcharge interne, il faudrait écrire `obj << cout` ce qui n'a pas de sens. On doit donc faire une fonction externe, et `friend` pour accéder aux membres privés.
</details>

---

## Question 12 : Opérateur d'entrée
Quelle différence y a-t-il entre les signatures de `<<` et `>>` ?

A) `>>` retourne void
B) `>>` prend l'objet par référence non-constante
C) `>>` est une méthode interne
D) Il n'y a aucune différence

<details>
<summary>Réponse</summary>

**B) `>>` prend l'objet par référence non-constante**

```cpp
ostream& operator<<(ostream &flow, const Complex &c);  // const
istream& operator>>(istream &flow, Complex &c);        // NON const
```

L'opérateur `>>` MODIFIE l'objet (lecture de données), donc pas de `const`.
</details>

---

## Question 13 : Conversion implicite
Avec la surcharge interne de `-`, que se passe-t-il avec `5 - z` ?

```cpp
class Complex {
public:
    Complex operator-(const Complex &c);
};
```

A) Ça fonctionne, 5 est converti en Complex
B) Erreur de compilation : 5.operator-(z) n'existe pas
C) Ça fonctionne, z est soustrait de 5
D) Erreur de compilation : type de retour incorrect

<details>
<summary>Réponse</summary>

**B) Erreur de compilation : 5.operator-(z) n'existe pas**

Avec une surcharge interne, `5 - z` est interprété comme `5.operator-(z)`, mais `int` n'a pas cette méthode. Solution : surcharge externe.
</details>

---

## Question 14 : Chaînage d'opérateurs
Quel code permet le chaînage `a += b += c` ?

A) `void operator+=(const Complex &c);`
B) `Complex operator+=(const Complex &c);`
C) `Complex& operator+=(const Complex &c) { ... return *this; }`
D) `static Complex& operator+=(Complex &a, const Complex &b);`

<details>
<summary>Réponse</summary>

**C) `Complex& operator+=(const Complex &c) { ... return *this; }`**

Pour permettre le chaînage, il faut :
1. Retourner `Complex&` (référence)
2. Retourner `*this` (l'objet modifié)

Le chaînage s'évalue de droite à gauche : `a += (b += c)`
</details>

---

## Question 15 : Opérateur unaire opposé
Quelle est la signature correcte pour l'opérateur `-` unaire (opposé) en surcharge interne ?

A) `Complex operator-();`
B) `Complex operator-(const Complex &c);`
C) `Complex& operator-();`
D) `void operator-();`

<details>
<summary>Réponse</summary>

**A) `Complex operator-();`**

L'opérateur unaire `-` (opposé) :
- Ne prend aucun paramètre (opérateur unaire)
- Retourne un nouvel objet (la copie opposée)
- Ne modifie pas l'original

Exemple : `Complex zz = -z;`
</details>

---

## Question 16 : Priorité des opérateurs
Peut-on modifier la priorité de l'opérateur `+` pour qu'il soit évalué avant `*` ?

A) Oui, avec un mot-clé spécial
B) Oui, en définissant la surcharge externe
C) Non, c'est impossible
D) Oui, avec un attribut de classe

<details>
<summary>Réponse</summary>

**C) Non, c'est impossible**

On ne peut PAS :
- Modifier la priorité des opérateurs
- Modifier l'associativité
- Changer le nombre d'opérandes

La surcharge permet seulement de définir le COMPORTEMENT, pas les règles syntaxiques.
</details>

---

## Question 17 : Mot-clé operator
Quelle syntaxe est correcte pour déclarer une surcharge de `+` ?

A) `Complex +(const Complex &c);`
B) `Complex operator+(const Complex &c);`
C) `Complex add(const Complex &c);`
D) `Complex operator + (const Complex &c);`

<details>
<summary>Réponse</summary>

**B) `Complex operator+(const Complex &c);`**

Le mot-clé `operator` est obligatoire et doit être collé au symbole de l'opérateur (pas d'espace).
</details>

---

## Question 18 : Comparaison et parenthèses
Quel code est correct ?

```cpp
Complex z, zz;
```

A) `cout << z == zz << endl;`
B) `cout << (z == zz) << endl;`
C) Les deux sont corrects
D) Aucun des deux

<details>
<summary>Réponse</summary>

**B) `cout << (z == zz) << endl;`**

Sans parenthèses, l'évaluation est : `(cout << z) == zz` ce qui n'a pas de sens.

Avec parenthèses : `cout << (true/false) << endl` ✓
</details>

---

## Question 19 : Opérateurs obligatoirement internes
Parmi ces opérateurs, lequel DOIT être surchargé en interne ?

A) `+`
B) `==`
C) `[]`
D) `<<`

<details>
<summary>Réponse</summary>

**C) `[]`**

Les opérateurs qui DOIVENT être des méthodes de classe (interne) :
- `[]` (indexation)
- `()` (appel de fonction)
- `->` (déréférencement)
- `=` (assignation)
</details>

---

## Question 20 : Paramètre const
Pourquoi utilise-t-on `const` dans `Complex operator+(const Complex &c)` ?

A) Pour empêcher la modification de l'objet courant
B) Pour empêcher la modification du paramètre
C) Pour permettre le chaînage
D) Pour améliorer les performances

<details>
<summary>Réponse</summary>

**B) Pour empêcher la modification du paramètre**

Le `const` garantit que le paramètre `c` ne sera pas modifié. C'est une bonne pratique pour les opérateurs qui ne doivent pas modifier leurs opérandes (comme `+`, `-`, `*`, `==`).
</details>

---

## Question 21 : Retour par référence vs valeur
Pourquoi `operator+` retourne `Complex` alors que `operator+=` retourne `Complex&` ?

A) C'est une erreur, les deux doivent retourner Complex&
B) `+` crée un nouvel objet, `+=` modifie l'existant
C) `+` est plus rapide avec une valeur
D) C'est arbitraire, les deux fonctionnent

<details>
<summary>Réponse</summary>

**B) `+` crée un nouvel objet, `+=` modifie l'existant**

- `a + b` : crée un NOUVEAU Complex → retourne la copie
- `a += b` : MODIFIE `a` → retourne `*this` par référence

Exemple :
```cpp
Complex c1(1, 2), c2(3, 4);
Complex c3 = c1 + c2;  // Nouveau objet
c1 += c2;              // c1 est modifié
```
</details>

---

## Question 22 : Appel explicite
Comment appeler explicitement l'opérateur `+` en version suffixe ?

```cpp
Complex z(1, 2);
```

A) `z.operator++()`
B) `z.operator++(0)`
C) `z.operator++(int)`
D) `++z`

<details>
<summary>Réponse</summary>

**B) `z.operator++(0)`**

Pour la version suffixe, on peut passer n'importe quel entier (0, 1, 666...) :
```cpp
z++;              // Notation naturelle
z.operator++(0);  // Appel explicite (int fictif)
```
</details>

---

## Question 23 : Auto-affectation
Pourquoi faut-il gérer `a = a` dans l'opérateur d'assignation ?

A) C'est une erreur de syntaxe
B) Pour éviter de détruire l'objet avant de le copier
C) Pour améliorer les performances
D) Ce n'est pas nécessaire

<details>
<summary>Réponse</summary>

**B) Pour éviter de détruire l'objet avant de le copier**

Sans vérification `if (this != &other)` :
```cpp
Complex& operator=(const Complex &other) {
    delete ptr;              // Détruit notre mémoire
    ptr = new int(*other.ptr); // other.ptr est invalide si this == &other !
}
```

Avec `a = a`, on détruit `a.ptr` puis on essaie de lire `a.ptr` → CRASH !
</details>

---

## Question 24 : Surcharge et héritage
Si on surcharge `operator+` dans une classe parent, que se passe-t-il dans la classe enfant ?

A) L'enfant hérite de l'opérateur
B) L'enfant doit redéfinir l'opérateur
C) Erreur de compilation
D) L'opérateur est automatiquement adapté

<details>
<summary>Réponse</summary>

**A) L'enfant hérite de l'opérateur**

Les opérateurs surchargés sont des méthodes comme les autres, ils sont donc hérités. L'enfant peut les redéfinir s'il le souhaite (surcharge/masquage).
</details>

---

## Question 25 : Cohérence des opérateurs
Si on surcharge `==`, quel autre opérateur devrait-on généralement surcharger ?

A) `<`
B) `!=`
C) `>`
D) `<=`

<details>
<summary>Réponse</summary>

**B) `!=`**

Par cohérence, si on définit `==`, on devrait définir `!=` :
```cpp
bool operator==(const Complex &c) const {
    return (a == c.a) && (b == c.b);
}

bool operator!=(const Complex &c) const {
    return !(*this == c);  // Réutilise ==
}
```
</details>

---

## Récapitulatif des points clés

### ✅ À retenir

1. **Surcharge interne** : méthode de classe, 1 paramètre pour opérateur binaire
2. **Surcharge externe** : fonction friend, 2 paramètres pour opérateur binaire
3. **Préfixe `++i`** : `Complex& operator++()` - retourne référence
4. **Suffixe `i++`** : `Complex operator++(int)` - retourne copie
5. **Opérateurs arithmétiques** : préférer externe (+, -, *, /)
6. **Opérateurs composés** : préférer interne (+=, -=, *=, /=)
7. **`[]`** : obligatoirement interne
8. **`<<` et `>>`** : obligatoirement externe friend
9. **Retourner `*this`** : pour le chaînage (+=, =, etc.)
10. **Const** : pour les paramètres non modifiés

### ❌ Erreurs courantes

- Oublier le paramètre fictif `int` pour la version suffixe
- Ne pas retourner `*this` dans les opérateurs composés
- Utiliser surcharge interne pour << ou >>
- Ne pas vérifier l'auto-affectation dans operator=
- Oublier les parenthèses avec << : `cout << (a == b);`
- Mélanger les types de retour (référence vs valeur)

### 📊 Tableau récapitulatif

| Opérateur | Type recommandé | Retour | Const param |
|-----------|-----------------|--------|-------------|
| `+`, `-`, `*`, `/` | Externe | Valeur | Oui |
| `+=`, `-=`, `*=`, `/=` | Interne | Référence | Oui |
| `==`, `!=`, `<`, `>` | Externe | bool | Oui |
| `++` préfixe | Interne | Référence | - |
| `++` suffixe | Interne | Valeur | - |
| `[]` | **Interne obligatoire** | Référence | - |
| `<<` | **Externe friend obligatoire** | ostream& | Oui |
| `>>` | **Externe friend obligatoire** | istream& | **Non** |
