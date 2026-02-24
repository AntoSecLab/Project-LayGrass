# QCM C++ - Chapitres 1, 2 et 3

## Instructions
- **60 questions** au total (20 par chapitre)
- **1 seule bonne réponse** par question (sauf indication contraire)
- **Barème** : 1 point par bonne réponse
- **Temps conseillé** : 60 minutes
- **Les réponses sont à la fin du document**

---

# CHAPITRE 1 : Transition C → C++ (20 questions)

## Question 1.1
Quel opérateur est utilisé pour afficher sur la sortie standard en C++ ?
- A) `printf`
- B) `<<`
- C) `->`
- D) `::`

## Question 1.2
Quelle ligne de code lit UNE LIGNE COMPLÈTE (avec espaces) depuis l'entrée standard ?
- A) `cin >> str;`
- B) `scanf("%s", str);`
- C) `getline(cin, str);`
- D) `cin.get(str);`

## Question 1.3
Que vaut `x` après ce code ?
```cpp
bool x = (5 > 3) && (2 < 1);
```
- A) `true`
- B) `false`
- C) `1`
- D) Erreur de compilation

## Question 1.4
Quelle est la différence entre une référence et un pointeur ?
- A) Aucune différence
- B) Une référence ne peut pas être NULL, un pointeur oui
- C) Une référence doit être déréférencée avec `*`
- D) Un pointeur est plus rapide

## Question 1.5
Quel code est CORRECT pour allouer dynamiquement un tableau de 10 entiers ?
- A) `int tab[10] = new int;`
- B) `int *tab = new int[10];`
- C) `int *tab = malloc(10 * sizeof(int));`
- D) `int *tab = new int(10);`

## Question 1.6
Comment libérer un tableau alloué avec `new[]` ?
- A) `free(tab);`
- B) `delete tab;`
- C) `delete[] tab;`
- D) `remove(tab);`

## Question 1.7
Que fait ce code ?
```cpp
string s1 = "Hello";
string s2 = " World";
string s3 = s1 + s2;
```
- A) Erreur de compilation
- B) Concatène les deux chaînes
- C) Additionne les longueurs
- D) Compare les chaînes

## Question 1.8
Quelle fonction retourne la longueur d'une `string` ?
- A) `size()`
- B) `length()`
- C) Les deux
- D) `count()`

## Question 1.9
Considérez cette déclaration : `void func(int a, int b = 5, int c = 10);`
Quel appel est INVALIDE ?
- A) `func(1, 2, 3);`
- B) `func(1, 2);`
- C) `func(1);`
- D) `func();`

## Question 1.10
Qu'est-ce que la surcharge de fonction (function overloading) ?
- A) Appeler une fonction plusieurs fois
- B) Avoir plusieurs fonctions avec le même nom mais des signatures différentes
- C) Avoir plusieurs fonctions avec des noms différents
- D) Utiliser des arguments par défaut

## Question 1.11
Ces deux fonctions peuvent-elles coexister ?
```cpp
int getValue();
double getValue();
```
- A) Oui
- B) Non, le type de retour seul ne suffit pas
- C) Oui, si elles sont dans des fichiers différents
- D) Non, C++ n'autorise pas la surcharge

## Question 1.12
Que se passe-t-il dans ce code ?
```cpp
void modify(int x) { x = 10; }
int main() {
    int a = 5;
    modify(a);
    cout << a;  // Affiche quoi ?
}
```
- A) `5` (passage par valeur)
- B) `10` (modification réussie)
- C) Erreur de compilation
- D) Comportement indéfini

## Question 1.13
Comment passer un argument par référence en C++ ?
- A) `void func(int x)`
- B) `void func(int *x)`
- C) `void func(int &x)`
- D) `void func(int &&x)`

## Question 1.14
Quel est l'avantage de passer par référence constante (`const Type &`) ?
- A) Éviter la copie tout en empêchant la modification
- B) Rendre le code plus rapide
- C) Permettre la modification
- D) Aucun avantage

## Question 1.15
Après ce code, que vaut `y` ?
```cpp
int x = 10;
int &ref = x;
ref = 20;
int y = x;
```
- A) `10`
- B) `20`
- C) `0`
- D) Erreur

## Question 1.16
Quel code libère correctement un tableau 2D dynamique ?
```cpp
int **tab = new int*[3];
for (int i = 0; i < 3; i++) tab[i] = new int[5];
```
- A) `delete[] tab;`
- B) `for (int i = 0; i < 3; i++) delete[] tab[i]; delete[] tab;`
- C) `delete tab;`
- D) `free(tab);`

## Question 1.17
Que fait `cin.ignore()` ?
- A) Ignore l'entrée utilisateur
- B) Vide le buffer d'entrée
- C) Ignore les erreurs
- D) Ferme le flux d'entrée

## Question 1.18
Quelle comparaison est VRAIE ?
```cpp
string s1 = "abc";
string s2 = "xyz";
```
- A) `s1 < s2` (ordre alphabétique)
- B) `s1 > s2`
- C) `s1 == s2`
- D) Erreur de compilation

## Question 1.19
Quel include est nécessaire pour utiliser `cout` ?
- A) `<stdio.h>`
- B) `<iostream>`
- C) `<output>`
- D) `<stream>`

## Question 1.20
Que signifie `endl` ?
- A) End line
- B) End of file
- C) Retour à la ligne + flush du buffer
- D) Fin du programme

---

# CHAPITRE 2 : Déclaration de Classes et Objets (20 questions)

## Question 2.1
Quelle est la visibilité par défaut des membres d'une classe en C++ ?
- A) `public`
- B) `private`
- C) `protected`
- D) Aucune

## Question 2.2
Quel est le principe d'encapsulation ?
- A) Tout rendre public
- B) Attributs privés, méthodes publiques, accès contrôlé
- C) Utiliser des classes
- D) Séparer en fichiers .hpp et .cpp

## Question 2.3
Dans quel fichier doit-on mettre `using namespace std;` ?
- A) Dans le .hpp uniquement
- B) Dans le .cpp uniquement
- C) Dans les deux
- D) Nulle part

## Question 2.4
À quoi servent les include guards (#ifndef, #define, #endif) ?
- A) Protéger contre les virus
- B) Empêcher l'inclusion multiple du même fichier
- C) Accélérer la compilation
- D) Détecter les erreurs

## Question 2.5
Que signifie l'opérateur `::` ?
- A) Résolution de portée (scope resolution)
- B) Héritage
- C) Pointeur vers membre
- D) Comparaison

## Question 2.6
Combien de constructeurs par défaut peut avoir une classe ?
- A) 0
- B) 1
- C) 2
- D) Autant qu'on veut

## Question 2.7
Quelle est la meilleure façon d'initialiser les attributs dans un constructeur ?
- A) Dans le corps du constructeur
- B) Avec une liste d'initialisation
- C) Les deux sont équivalentes
- D) Dans la déclaration de la classe

## Question 2.8
Un destructeur peut-il avoir des paramètres ?
- A) Oui
- B) Non
- C) Oui, mais facultatif
- D) Seulement des paramètres par défaut

## Question 2.9
Combien de destructeurs peut avoir une classe ?
- A) 0
- B) 1
- C) Autant qu'on veut
- D) Dépend du nombre de constructeurs

## Question 2.10
Que représente `this` dans une méthode ?
- A) Le nom de la classe
- B) Un pointeur vers l'objet courant
- C) Le premier attribut
- D) Le constructeur

## Question 2.11
Que représente `*this` ?
- A) Un pointeur
- B) L'adresse de l'objet
- C) L'objet lui-même
- D) Erreur de syntaxe

## Question 2.12
Comment initialiser un attribut de classe (`static`) ?
- A) Dans la déclaration de la classe (.hpp)
- B) Dans le .cpp, en dehors de la classe
- C) Dans le constructeur
- D) Impossible

## Question 2.13
Une méthode `static` peut-elle accéder à un attribut non-static ?
- A) Oui
- B) Non
- C) Seulement en lecture
- D) Avec `this->`

## Question 2.14
Comment appelle-t-on une méthode de classe (static) ?
- A) `objet.methode()`
- B) `ClassName::methode()`
- C) `this->methode()`
- D) Impossible

## Question 2.15
Que signifie `const` après une méthode ?
```cpp
int getValue() const;
```
- A) La méthode retourne une constante
- B) La méthode ne modifie pas les attributs
- C) La méthode est statique
- D) Le paramètre est constant

## Question 2.16
Quel opérateur utilise-t-on pour accéder aux membres d'un objet via un pointeur ?
- A) `.`
- B) `->`
- C) `::`
- D) `*`

## Question 2.17
Comment créer un tableau dynamique de 5 objets `MyClass` ?
- A) `MyClass tab[5] = new MyClass;`
- B) `MyClass *tab = new MyClass[5];`
- C) `MyClass tab = new MyClass[5];`
- D) `MyClass *tab[5] = new MyClass;`

## Question 2.18
Qu'est-ce qu'une fonction amie (`friend`) ?
- A) Une fonction définie dans la classe
- B) Une fonction externe ayant accès aux membres privés
- C) Une méthode publique
- D) Un constructeur

## Question 2.19
Quand le destructeur est-il appelé pour un objet local ?
- A) Au début du programme
- B) À la fin du programme
- C) À la fin de son bloc de portée
- D) Jamais automatiquement

## Question 2.20
Comment détruire un objet alloué dynamiquement ?
```cpp
MyClass *ptr = new MyClass();
```
- A) `delete[] ptr;`
- B) `delete ptr;`
- C) `free(ptr);`
- D) Automatiquement

---

# CHAPITRE 3 : Pointeurs et Références avec Objets (20 questions)

## Question 3.1
Qu'est-ce qu'une "shallow copy" (copie superficielle) ?
- A) Copier uniquement les pointeurs (adresses)
- B) Copier les valeurs pointées
- C) Copier partiellement l'objet
- D) Ne rien copier

## Question 3.2
Pourquoi le constructeur de copie par défaut peut être problématique ?
- A) Il est trop lent
- B) Il fait une shallow copy des pointeurs
- C) Il ne copie rien
- D) Il n'existe pas

## Question 3.3
Quelle est la signature correcte d'un constructeur de copie ?
- A) `MyClass(MyClass other);`
- B) `MyClass(const MyClass &other);`
- C) `MyClass(MyClass *other);`
- D) `MyClass(const MyClass other);`

## Question 3.4
Quand le constructeur de copie est-il appelé ? (plusieurs réponses possibles)
- A) `MyClass b = a;`
- B) `MyClass b(a);`
- C) Passage par valeur
- D) Toutes les réponses

## Question 3.5
Quelle est la différence entre constructeur de copie et opérateur d'affectation ?
- A) Aucune
- B) Copie = objet n'existe pas, Affectation = objet existe déjà
- C) L'affectation est plus rapide
- D) Le constructeur est appelé manuellement

## Question 3.6
Que doit faire l'opérateur d'affectation en PREMIER ?
- A) Copier les données
- B) Vérifier l'auto-affectation
- C) Libérer l'ancienne mémoire
- D) Retourner `*this`

## Question 3.7
Pourquoi vérifier l'auto-affectation (`this != &other`) ?
```cpp
a = a;
```
- A) Pour optimiser
- B) Pour éviter de libérer puis utiliser une mémoire invalide
- C) Ce n'est pas nécessaire
- D) Pour éviter une erreur de compilation

## Question 3.8
Que doit retourner l'opérateur d'affectation ?
- A) `void`
- B) `*this`
- C) `this`
- D) Une copie de l'objet

## Question 3.9
Pourquoi retourner `*this` dans l'opérateur d'affectation ?
- A) Pour permettre le chaînage : `a = b = c;`
- B) C'est obligatoire en C++
- C) Pour éviter les fuites mémoire
- D) Aucune raison

## Question 3.10
Que signifie OCCF (Orthodox Canonical Class Form) ?
- A) Un style de code
- B) Une classe avec constructeur par défaut, constructeur de copie, opérateur d'affectation et destructeur
- C) Une classe avec seulement des méthodes const
- D) Une classe sans pointeurs

## Question 3.11
Quand doit-on mettre une classe en OCCF ?
- A) Toujours
- B) Quand elle contient des pointeurs (mémoire dynamique)
- C) Jamais
- D) Seulement si elle est complexe

## Question 3.12
Combien d'éléments obligatoires dans l'OCCF ?
- A) 2
- B) 3
- C) 4
- D) 5

## Question 3.13
Qu'est-ce que la composition ?
- A) Une relation faible où les objets existent indépendamment
- B) Une relation forte où le composite possède et gère le composant
- C) L'héritage
- D) Une fonction

## Question 3.14
Comment implémenter une composition en C++ ?
- A) Avec un pointeur vers l'objet
- B) Avec un objet membre (pas de pointeur)
- C) Avec une référence
- D) Avec l'héritage

## Question 3.15
Qu'est-ce que l'agrégation ?
- A) Une relation forte de possession
- B) Une relation faible où les objets existent indépendamment
- C) La somme de plusieurs objets
- D) Un tableau d'objets

## Question 3.16
Comment implémenter une agrégation en C++ ?
- A) Avec un objet membre
- B) Avec un pointeur vers l'objet (référence externe)
- C) Avec une copie
- D) Impossible

## Question 3.17
En composition, qui détruit le composant ?
- A) Le composant se détruit lui-même
- B) Le composite (dans son destructeur)
- C) Le programme principal
- D) Personne, destruction automatique

## Question 3.18
En agrégation, que fait le destructeur de l'agrégat avec les objets agrégés ?
- A) Il les détruit avec `delete`
- B) Il ne fait rien (ils existent indépendamment)
- C) Il les copie
- D) Il les libère avec `free`

## Question 3.19
Quel symbole UML représente la composition ?
- A) →
- B) ◇ (losange vide)
- C) ◆ (losange plein)
- D) ○

## Question 3.20
Quel exemple correspond à une COMPOSITION ?
- A) Cours et Étudiants
- B) Voiture et Moteur
- C) Bibliothèque et Livres
- D) Playlist et Chansons

---

# QUESTIONS BONUS (5 questions)

## Question B.1
Quelle est la sortie de ce programme ?
```cpp
int main() {
    int x = 5;
    int &ref = x;
    ref++;
    cout << x << " " << ref;
}
```
- A) `5 6`
- B) `6 6`
- C) `5 5`
- D) Erreur

## Question B.2
Combien de fois le destructeur est-il appelé ?
```cpp
{
    MyClass a;
    MyClass b = a;
    MyClass c;
    c = a;
}
```
- A) 1
- B) 2
- C) 3
- D) 4

## Question B.3
Quel code crée une fuite mémoire (memory leak) ?
- A) `int *p = new int; delete p;`
- B) `int *p = new int;` (sans delete)
- C) `int p = 5;`
- D) `int *p = &x;`

## Question B.4
Dans quelle relation "Personne" et "Cœur" sont-ils ?
- A) Agrégation
- B) Composition
- C) Héritage
- D) Aucune

## Question B.5
Quelle méthode peut modifier les attributs d'un objet constant ?
```cpp
const MyClass obj;
```
- A) `void method();`
- B) `void method() const;`
- C) `static void method();`
- D) Aucune

---

# RÉPONSES

## Chapitre 1
| Q | Réponse | Explication |
|---|---------|-------------|
| 1.1 | B | `<<` est l'opérateur d'insertion pour cout |
| 1.2 | C | `getline(cin, str)` lit toute la ligne avec espaces |
| 1.3 | B | `(5>3)` est true, `(2<1)` est false, true && false = false |
| 1.4 | B | Une référence ne peut pas être NULL, doit être initialisée |
| 1.5 | B | `int *tab = new int[10];` est la syntaxe correcte |
| 1.6 | C | `delete[]` pour les tableaux alloués avec `new[]` |
| 1.7 | B | L'opérateur + concatène les strings |
| 1.8 | C | `size()` et `length()` font la même chose |
| 1.9 | D | `func()` invalide car `a` n'a pas de valeur par défaut |
| 1.10 | B | Surcharge = même nom, signatures différentes |
| 1.11 | B | Le type de retour seul ne suffit pas |
| 1.12 | A | Passage par valeur, l'original n'est pas modifié |
| 1.13 | C | `int &x` pour passer par référence |
| 1.14 | A | Pas de copie coûteuse + protection contre modification |
| 1.15 | B | ref est un alias de x, modifier ref modifie x |
| 1.16 | B | Libérer chaque ligne puis le tableau de pointeurs |
| 1.17 | B | Vide le buffer d'entrée |
| 1.18 | A | "abc" < "xyz" en ordre alphabétique |
| 1.19 | B | `<iostream>` pour cin, cout, cerr, clog |
| 1.20 | C | Retour ligne + flush du buffer |

**Score /20**

## Chapitre 2
| Q | Réponse | Explication |
|---|---------|-------------|
| 2.1 | B | `private` par défaut dans une classe |
| 2.2 | B | Attributs privés, méthodes publiques, accès contrôlé |
| 2.3 | B | Uniquement dans .cpp, jamais dans .hpp |
| 2.4 | B | Empêcher l'inclusion multiple |
| 2.5 | A | Résolution de portée (scope resolution operator) |
| 2.6 | B | Un seul constructeur par défaut |
| 2.7 | B | Liste d'initialisation (plus efficace) |
| 2.8 | B | Non, le destructeur n'a jamais de paramètres |
| 2.9 | B | Un seul destructeur (pas de surcharge) |
| 2.10 | B | Pointeur vers l'objet courant |
| 2.11 | C | L'objet lui-même (déréférencement de this) |
| 2.12 | B | Dans le .cpp, hors de la classe |
| 2.13 | B | Non, pas d'accès à `this` dans static |
| 2.14 | B | `ClassName::methode()` sans objet |
| 2.15 | B | La méthode ne modifie pas les attributs |
| 2.16 | B | `->` pour les pointeurs |
| 2.17 | B | `MyClass *tab = new MyClass[5];` |
| 2.18 | B | Fonction externe avec accès aux membres privés |
| 2.19 | C | À la fin de son bloc de portée |
| 2.20 | B | `delete ptr;` (pas delete[]) |

**Score /20**

## Chapitre 3
| Q | Réponse | Explication |
|---|---------|-------------|
| 3.1 | A | Copie seulement les adresses, pas les données pointées |
| 3.2 | B | Fait une shallow copy (problème avec pointeurs) |
| 3.3 | B | `MyClass(const MyClass &other)` |
| 3.4 | D | Toutes ces situations appellent le constructeur de copie |
| 3.5 | B | Copie crée un nouvel objet, affectation sur objet existant |
| 3.6 | B | Vérifier l'auto-affectation d'abord |
| 3.7 | B | Éviter de libérer puis utiliser mémoire invalide |
| 3.8 | B | Retourner `*this` (référence à l'objet) |
| 3.9 | A | Permet le chaînage `a = b = c;` |
| 3.10 | B | Forme canonique avec 4 méthodes essentielles |
| 3.11 | B | Obligatoire quand il y a des pointeurs |
| 3.12 | C | 4 éléments (constructeur défaut, copie, affectation, destructeur) |
| 3.13 | B | Relation forte, composite possède le composant |
| 3.14 | B | Objet membre (pas de pointeur) |
| 3.15 | B | Relation faible, existence indépendante |
| 3.16 | B | Pointeur vers objet (référence externe) |
| 3.17 | B | Le composite détruit dans son destructeur |
| 3.18 | B | Ne fait rien, ils existent indépendamment |
| 3.19 | C | ◆ losange plein |
| 3.20 | B | Voiture et Moteur (moteur n'existe pas sans voiture) |

**Score /20**

## Questions Bonus
| Q | Réponse | Explication |
|---|---------|-------------|
| B.1 | B | ref est un alias de x, les deux valent 6 |
| B.2 | C | 3 objets créés (a, b, c) = 3 destructeurs |
| B.3 | B | Allocation sans libération = fuite mémoire |
| B.4 | B | Composition (cœur n'existe pas sans personne) |
| B.5 | D | Aucune méthode non-const ne peut être appelée sur objet const |

**Score /5**

---

# BARÈME FINAL

**Score Total : /65**

- **58-65** : Excellent (89-100%)
- **52-57** : Très bien (80-88%)
- **45-51** : Bien (69-79%)
- **39-44** : Assez bien (60-68%)
- **33-38** : Passable (50-59%)
- **< 33** : Insuffisant - Révision nécessaire

---

# ANALYSE DES ERREURS

Après avoir corrigé votre QCM, identifiez vos points faibles :

## Si vous avez des erreurs en Chapitre 1 :
- Révisez : [Fiche 1-9] Input/Output, références, new/delete, strings, fonctions

## Si vous avez des erreurs en Chapitre 2 :
- Révisez : [Fiche 10-19] Classes, constructeurs, destructeurs, static, const

## Si vous avez des erreurs en Chapitre 3 :
- Révisez : [Fiche 20-25] OCCF, constructeur de copie, affectation, composition/agrégation

## Erreurs fréquentes à revoir :
- [ ] Différence new/delete vs new[]/delete[]
- [ ] Shallow copy vs deep copy
- [ ] Constructeur de copie vs opérateur d'affectation
- [ ] Composition vs agrégation
- [ ] static (initialisation et accès)
- [ ] const (méthodes et paramètres)
- [ ] Références vs pointeurs

---

**Bon courage pour le QCM ! 📝**