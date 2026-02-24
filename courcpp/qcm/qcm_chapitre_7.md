# QCM C++ - Chapitre 7 : Compléments C++ (Templates, STL, Smart Pointers)

## Instructions
- **70 questions** au total
- **3 parties** thématiques pour une progression pédagogique
- **1 seule bonne réponse** par question (sauf indication contraire)
- **Barème** : 1 point par bonne réponse
- **Temps conseillé** : 70 minutes
- **Les réponses sont à la fin du document**

---

# PARTIE 1 : Templates (20 questions)

## Question 1.1
Quel est l'objectif principal des templates ?
- A) Améliorer les performances
- B) Factoriser le code pour fonctionner avec n'importe quel type
- C) Remplacer l'héritage
- D) Gérer la mémoire automatiquement

## Question 1.2
Quelle est la syntaxe correcte pour déclarer un template de fonction ?
- A) `template <type T>`
- B) `template <typename T>`
- C) `template [typename T]`
- D) `generic <typename T>`

## Question 1.3
Ces deux déclarations sont-elles équivalentes ?
```cpp
template <typename T>
template <class T>
```
- A) Oui, équivalentes
- B) Non, typename pour types, class pour classes
- C) Non, class est obsolète
- D) Oui, mais typename est recommandé

## Question 1.4
Quand est instanciée une fonction template ?
- A) À la compilation, quand elle est appelée avec un type concret
- B) À l'exécution
- C) À la déclaration
- D) Quand on écrit le template

## Question 1.5
Peut-on séparer la déclaration et l'implémentation d'un template ?
```cpp
// MyClass.hpp
template <typename T>
class MyClass {
    void method();
};

// MyClass.cpp
template <typename T>
void MyClass<T>::method() { }
```
- A) Oui, comme une classe normale
- B) Non, tout doit être dans le même fichier (.hpp)
- C) Oui, mais déconseillé
- D) Seulement pour les fonctions, pas les classes

## Question 1.6
Si une version template ET une version classique existent, laquelle est appelée ?
```cpp
int maximum(int x, int y);           // Version classique
template <typename T>
T maximum(T x, T y);                 // Version template

int a = 5, b = 3;
maximum(a, b);
```
- A) La version template
- B) La version classique
- C) Erreur d'ambiguïté
- D) Les deux

## Question 1.7
Cette fonction template est-elle correcte ?
```cpp
template <typename T>
T maximum(T x, T y) {
    if (x > y) return x;
    else return y;
}
```
- A) Oui
- B) Non, syntaxe incorrecte
- C) Oui, mais T doit avoir l'opérateur > surchargé
- D) Non, il faut spécifier le type de retour

## Question 1.8
Comment déclarer une classe template ?
- A) `template <typename T> class Array { };`
- B) `generic class Array<T> { };`
- C) `class Array<typename T> { };`
- D) `template class Array<T> { };`

## Question 1.9
Quelle est la syntaxe correcte pour implémenter une méthode HORS d'une classe template ?
```cpp
template <class T>
class Array {
    T& operator[](int i);
};
```
- A) `T& Array::operator[](int i) { }`
- B) `template <class T> T& Array::operator[](int i) { }`
- C) `template <class T> T& Array<T>::operator[](int i) { }`
- D) `T& Array<T>::operator[](int i) { }`

## Question 1.10
Comment utiliser une classe template ?
```cpp
template <class T>
class Array { };
```
- A) `Array a(10);`
- B) `Array<int> a(10);`
- C) `Array[int] a(10);`
- D) `Array::int a(10);`

## Question 1.11
Peut-on donner une valeur par défaut à un paramètre de template ?
```cpp
template <class T = int>
class Array { };
```
- A) Non
- B) Oui
- C) Seulement pour les fonctions
- D) Seulement pour les classes

## Question 1.12
Comment utiliser une classe template avec une valeur par défaut ?
```cpp
template <class T = int>
class Array { };
```
- A) `Array a(10);`
- B) `Array<> a(10);`
- C) `Array<int> a(10);`
- D) B et C sont corrects

## Question 1.13
Peut-on paramétrer une classe par une VARIABLE (pas seulement un type) ?
```cpp
template <class T, int nb = 1>
class Array {
    T* tab;
};
```
- A) Non, seulement des types
- B) Oui
- C) Seulement avec typename
- D) Seulement pour les entiers

## Question 1.14
Combien de paramètres peut avoir un template ?
- A) 1 uniquement
- B) 2 maximum
- C) Autant qu'on veut
- D) Jusqu'à 5

## Question 1.15
Une méthode virtuelle peut-elle être un template ?
```cpp
class Base {
    template <typename T>
    virtual void display(T value) { }
};
```
- A) Oui
- B) Non
- C) Seulement dans les classes template
- D) Seulement avec C++17

## Question 1.16
Une méthode template peut-elle être dans une classe NON template ?
```cpp
class MyClass {
public:
    template <typename T>
    void display(T value) { cout << value; }
};
```
- A) Non
- B) Oui
- C) Seulement si static
- D) Seulement si inline

## Question 1.17
Chaque paramètre de template doit-il être utilisé dans la signature de la fonction ?
```cpp
template <typename T, typename U>
T maximum(T x, T y) {  // U n'est pas utilisé
    return (x > y) ? x : y;
}
```
- A) Non, ce n'est pas nécessaire
- B) Oui, obligatoire
- C) Seulement pour les classes
- D) Seulement pour les fonctions

## Question 1.18
Où doit-on mettre le code d'un template de classe ?
- A) Déclaration dans .hpp, implémentation dans .cpp
- B) Tout dans le .hpp
- C) Tout dans le .cpp
- D) Peu importe

## Question 1.19
Que se passe-t-il à la compilation d'un template ?
- A) Une seule version est compilée
- B) Une version est générée pour CHAQUE type utilisé
- C) Le code reste générique
- D) Rien, c'est à l'exécution

## Question 1.20
Quel est l'avantage principal des templates par rapport à la surcharge ?
- A) Meilleure performance
- B) Code écrit une seule fois au lieu de le dupliquer
- C) Plus facile à déboguer
- D) Compilation plus rapide

---

# PARTIE 2 : STL - Containers, Iterators, Algorithms (25 questions)

## Question 2.1
Que signifie STL ?
- A) Standard Template Library
- B) Standard Type Library
- C) System Template Language
- D) Standard Tool Library

## Question 2.2
Quelles sont les trois catégories principales de la STL ?
- A) Classes, Fonctions, Variables
- B) Containers, Iterators, Algorithms
- C) Vector, Map, Set
- D) Sequence, Association, Adaptation

## Question 2.3
Quelle est la différence entre containers séquentiels et associatifs ?
- A) Séquentiels = linéaire/index, Associatifs = clé/recherche
- B) Séquentiels = rapides, Associatifs = lents
- C) Séquentiels = templates, Associatifs = classes normales
- D) Aucune différence

## Question 2.4
Parmi ces containers, lesquels sont séquentiels ? (Plusieurs réponses)
- A) vector
- B) map
- C) stack
- D) set

## Question 2.5
Comment déclarer un vector de 10 entiers initialisés à 0 ?
- A) `vector<int> a(10);`
- B) `vector<int> a[10];`
- C) `vector<int, 10> a;`
- D) `vector a(10);`

## Question 2.6
Comment ajouter un élément à la fin d'un vector ?
- A) `a.add(5);`
- B) `a.append(5);`
- C) `a.push_back(5);`
- D) `a.insert(5);`

## Question 2.7
Que fait `pop_back()` sur un vector ?
- A) Supprime le dernier élément et le retourne
- B) Supprime le dernier élément (ne retourne rien)
- C) Retourne le dernier élément sans le supprimer
- D) Supprime le premier élément

## Question 2.8
Quelle est la différence principale entre vector et deque ?
- A) deque est plus rapide
- B) deque permet ajout/suppression au début ET à la fin
- C) deque ne permet pas l'accès par index
- D) vector est obsolète

## Question 2.9
Comment ajouter un élément au DÉBUT d'une deque ?
- A) `d.push_back(0);`
- B) `d.push_front(0);`
- C) `d.insert_front(0);`
- D) `d.add_first(0);`

## Question 2.10
Quel est le principe d'une stack (pile) ?
- A) FIFO (First In, First Out)
- B) LIFO (Last In, First Out)
- C) Accès aléatoire
- D) Trié automatiquement

## Question 2.11
Quelle méthode consulte le sommet d'une stack SANS dépiler ?
- A) `s.peek();`
- B) `s.top();`
- C) `s.front();`
- D) `s.pop();`

## Question 2.12
Que retourne `pop()` pour une stack ?
- A) L'élément supprimé
- B) Rien (void)
- C) Un booléen
- D) Un itérateur

## Question 2.13
Quel est le principe d'une queue (file) ?
- A) LIFO (Last In, First Out)
- B) FIFO (First In, First Out)
- C) Trié automatiquement
- D) Accès par clé

## Question 2.14
Quelle caractéristique de priority_queue ?
- A) Éléments en ordre d'insertion
- B) Seul le plus GRAND élément est accessible
- C) Seul le plus PETIT élément est accessible
- D) Accès aléatoire à tous les éléments

## Question 2.15
Comment déclarer une map avec des clés string et des valeurs int ?
- A) `map<int, string> m;`
- B) `map<string, int> m;`
- C) `map[string: int] m;`
- D) `map m<string, int>;`

## Question 2.16
Comment accéder/modifier une valeur dans une map ?
```cpp
map<string, int> m;
```
- A) `m["Marina"] = 123;`
- B) `m.set("Marina", 123);`
- C) `m.put("Marina", 123);`
- D) `m.add("Marina", 123);`

## Question 2.17
Les éléments d'une map sont-ils triés ?
- A) Non, ordre d'insertion
- B) Oui, triés par CLÉ
- C) Oui, triés par VALEUR
- D) Non, ordre aléatoire

## Question 2.18
Quelles méthodes sont communes à TOUS les containers ?
- A) `push_back()`, `pop_back()`
- B) `size()`, `empty()`, `clear()`, `swap()`
- C) `begin()`, `end()`
- D) B et C

## Question 2.19
Que fait la méthode `clear()` ?
- A) Supprime le premier élément
- B) Supprime le dernier élément
- C) Vide complètement le container
- D) Trie les éléments

## Question 2.20
Qu'est-ce qu'un itérateur ?
- A) Une boucle for
- B) Un pointeur généralisé pour parcourir les containers
- C) Une fonction de tri
- D) Un type de container

## Question 2.21
Comment déclarer un itérateur sur un vector<int> ?
- A) `iterator<vector<int>> i;`
- B) `vector<int>::iterator i;`
- C) `int::iterator i;`
- D) `iterator i;`

## Question 2.22
Que retourne `a.end()` pour un container a ?
- A) Le dernier élément
- B) Un itérateur sur le dernier élément
- C) Un itérateur APRÈS le dernier élément
- D) La taille du container

## Question 2.23
Pour une map, comment accéder à la clé et la valeur via un itérateur ?
```cpp
map<string, int>::iterator i;
```
- A) `i.key` et `i.value`
- B) `i->first` et `i->second`
- C) `i[0]` et `i[1]`
- D) `i.left` et `i.right`

## Question 2.24
Quel algorithme permet de trier un container ?
- A) `sort(a.begin(), a.end());`
- B) `a.sort();`
- C) `order(a.begin(), a.end());`
- D) `a.order();`

## Question 2.25
Que retourne `find(a.begin(), a.end(), val)` si val n'est PAS trouvé ?
- A) `nullptr`
- B) `-1`
- C) `a.end()`
- D) Une exception

---

# PARTIE 3 : Smart Pointers (25 questions)

## Question 3.1
Quel est le problème principal avec les pointeurs bruts ?
- A) Lents
- B) Fuites mémoire si on oublie delete
- C) Syntaxe compliquée
- D) Ne fonctionnent pas avec les templates

## Question 3.2
Quel header faut-il inclure pour les smart pointers ?
- A) `#include <pointers>`
- B) `#include <smart>`
- C) `#include <memory>`
- D) `#include <unique>`

## Question 3.3
Quel est l'avantage principal des smart pointers ?
- A) Plus rapides que les pointeurs bruts
- B) Gestion automatique de la mémoire
- C) Syntaxe plus simple
- D) Occupent moins de mémoire

## Question 3.4
Combien de propriétaires peut avoir un unique_ptr ?
- A) Aucun
- B) Un seul (possession exclusive)
- C) Plusieurs
- D) Illimité

## Question 3.5
Peut-on copier un unique_ptr ?
```cpp
unique_ptr<int> p1(new int(5));
unique_ptr<int> p2 = p1;
```
- A) Oui
- B) Non, erreur de compilation
- C) Oui, mais déconseillé
- D) Seulement avec make_unique

## Question 3.6
Comment transférer la possession d'un unique_ptr ?
- A) `p2 = p1;`
- B) `p2 = move(p1);`
- C) `p2 = copy(p1);`
- D) `p2 = transfer(p1);`

## Question 3.7
Que devient p1 après `p2 = move(p1)` ?
- A) p1 reste valide
- B) p1 devient invalide (nullptr)
- C) p1 et p2 partagent l'objet
- D) Erreur de compilation

## Question 3.8
Que fait la méthode `reset()` sur un unique_ptr ?
```cpp
unique_ptr<int> p(new int(5));
p.reset(new int(10));
```
- A) Erreur
- B) Détruit l'ancien objet et le remplace par le nouveau
- C) Garde les deux objets
- D) Ne fait rien

## Question 3.9
Comment passer un unique_ptr en paramètre de fonction ?
- A) Par valeur (copie)
- B) Par référence
- C) Par pointeur
- D) Impossible

## Question 3.10
Cette fonction est-elle correcte ?
```cpp
void call(unique_ptr<int> p) {
    cout << *p;
}
```
- A) Oui
- B) Non, passage par valeur interdit (copie impossible)
- C) Oui, avec move()
- D) Non, syntaxe incorrecte

## Question 3.11
Combien de propriétaires peut avoir un shared_ptr ?
- A) Aucun
- B) Un seul
- C) Plusieurs (possession partagée)
- D) Deux maximum

## Question 3.12
Peut-on copier un shared_ptr ?
```cpp
shared_ptr<int> p1(new int(5));
shared_ptr<int> p2 = p1;
```
- A) Non, erreur de compilation
- B) Oui
- C) Seulement avec move()
- D) Seulement avec make_shared

## Question 3.13
Comment fonctionne la gestion mémoire de shared_ptr ?
- A) Détruit immédiatement après utilisation
- B) Compteur de références, détruit quand compteur = 0
- C) Détruit à la fin du programme
- D) Ne détruit jamais (garbage collector)

## Question 3.14
Quelle méthode retourne le nombre de shared_ptr partageant un objet ?
- A) `count()`
- B) `references()`
- C) `use_count()`
- D) `owners()`

## Question 3.15
Que se passe-t-il ici ?
```cpp
{
    shared_ptr<int> p1(new int(5));
    shared_ptr<int> p2 = p1;
    cout << p1.use_count();  // ?
}
```
- A) 1
- B) 2
- C) 0
- D) Erreur

## Question 3.16
Un weak_ptr affecte-t-il le compteur de références ?
- A) Oui
- B) Non
- C) Seulement si shared_ptr
- D) Dépend du contexte

## Question 3.17
Quelle est l'utilité principale de weak_ptr ?
- A) Performance
- B) Éviter les références circulaires
- C) Remplacer unique_ptr
- D) Économiser la mémoire

## Question 3.18
Peut-on créer un weak_ptr sans shared_ptr ?
- A) Oui
- B) Non, il doit être créé à partir d'un shared_ptr
- C) Seulement avec make_weak
- D) Oui, avec new

## Question 3.19
Quelle est la syntaxe recommandée pour créer un unique_ptr ?
- A) `unique_ptr<int> p(new int(5));`
- B) `auto p = make_unique<int>(5);`
- C) `unique_ptr<int> p = new int(5);`
- D) `auto p = new unique_ptr<int>(5);`

## Question 3.20
Quelle est la syntaxe recommandée pour créer un shared_ptr ?
- A) `shared_ptr<int> p(new int(5));`
- B) `auto p = make_shared<int>(5);`
- C) `shared_ptr<int> p = new int(5);`
- D) `auto p = new shared_ptr<int>(5);`

## Question 3.21
Que fait le mot-clé `auto` ?
- A) Alloue automatiquement la mémoire
- B) Déduit automatiquement le type de la variable
- C) Détruit automatiquement les objets
- D) Génère automatiquement le constructeur

## Question 3.22
Peut-on convertir unique_ptr → shared_ptr ?
- A) Non
- B) Oui, avec move()
- C) Oui, par copie
- D) Seulement dans l'autre sens

## Question 3.23
Peut-on convertir shared_ptr → unique_ptr ?
- A) Oui
- B) Non
- C) Seulement avec move()
- D) Seulement si use_count == 1

## Question 3.24
Quel smart pointer utiliser pour une possession exclusive (1-à-1) ?
- A) shared_ptr
- B) unique_ptr
- C) weak_ptr
- D) auto_ptr

## Question 3.25
Quel smart pointer utiliser pour une possession partagée (N-à-1) ?
- A) unique_ptr
- B) shared_ptr
- C) weak_ptr
- D) auto_ptr

---

# QUESTIONS BONUS (5 questions)

## Question B.1
Quelle est la sortie ?
```cpp
template <typename T>
T add(T a, T b) {
    return a + b;
}

int main() {
    cout << add(3, 4) << endl;
    cout << add(3.5, 4.2) << endl;
    return 0;
}
```
- A) 7 et 7.7
- B) Erreur de compilation
- C) 7 et 8
- D) 7.0 et 7.7

## Question B.2
Quelle est la sortie ?
```cpp
vector<int> a;
a.push_back(1);
a.push_back(2);
a.push_back(3);
a.pop_back();
cout << a.size();
```
- A) 3
- B) 2
- C) 1
- D) 0

## Question B.3
Quelle est la sortie ?
```cpp
stack<int> s;
s.push(1);
s.push(2);
s.push(3);
cout << s.top() << " ";
s.pop();
cout << s.top();
```
- A) 1 2
- B) 3 2
- C) 3 3
- D) 2 1

## Question B.4
Combien de fois le destructeur est-il appelé ?
```cpp
{
    shared_ptr<int> p1(new int(5));
    shared_ptr<int> p2 = p1;
    shared_ptr<int> p3 = p2;
}  // Fin du scope
```
- A) 0
- B) 1
- C) 2
- D) 3

## Question B.5
Cette situation crée-t-elle une fuite mémoire ?
```cpp
class Node {
public:
    shared_ptr<Node> next;
    shared_ptr<Node> prev;  // Référence circulaire
};

auto n1 = make_shared<Node>();
auto n2 = make_shared<Node>();
n1->next = n2;
n2->prev = n1;
```
- A) Non
- B) Oui, références circulaires
- C) Seulement si on oublie delete
- D) Dépend du compilateur

---

# RÉPONSES

## Partie 1 : Templates
| Q | Réponse | Explication |
|---|---------|-------------|
| 1.1 | B | Factoriser le code pour tous les types |
| 1.2 | B | `template <typename T>` |
| 1.3 | A | Oui, typename et class sont équivalents dans les templates |
| 1.4 | A | Instanciation à la compilation |
| 1.5 | B | Non, tout doit être dans le même fichier (.hpp) |
| 1.6 | B | La version classique est prioritaire |
| 1.7 | C | Oui, mais T doit avoir l'opérateur > |
| 1.8 | A | `template <typename T> class Array { };` |
| 1.9 | C | `template <class T> T& Array<T>::operator[](int i) { }` |
| 1.10 | B | `Array<int> a(10);` |
| 1.11 | B | Oui, valeurs par défaut possibles |
| 1.12 | D | `Array<> a(10);` ou `Array<int> a(10);` |
| 1.13 | B | Oui, variables possibles comme paramètres |
| 1.14 | C | Autant qu'on veut |
| 1.15 | B | Non, méthodes virtuelles ne peuvent pas être templates |
| 1.16 | B | Oui, classe non template peut avoir méthodes template |
| 1.17 | B | Oui, chaque paramètre doit être utilisé dans la signature |
| 1.18 | B | Tout dans le .hpp |
| 1.19 | B | Une version générée pour chaque type utilisé |
| 1.20 | B | Code écrit une seule fois |

**Score /20**

## Partie 2 : STL
| Q | Réponse | Explication |
|---|---------|-------------|
| 2.1 | A | Standard Template Library |
| 2.2 | B | Containers, Iterators, Algorithms |
| 2.3 | A | Séquentiels = linéaire/index, Associatifs = clé/recherche |
| 2.4 | A,C | vector et stack sont séquentiels |
| 2.5 | A | `vector<int> a(10);` |
| 2.6 | C | `a.push_back(5);` |
| 2.7 | B | Supprime le dernier (ne retourne rien) |
| 2.8 | B | deque: ajout/suppression aux deux bouts |
| 2.9 | B | `d.push_front(0);` |
| 2.10 | B | LIFO (Last In, First Out) |
| 2.11 | B | `s.top();` consulte sans dépiler |
| 2.12 | B | Rien (void) |
| 2.13 | B | FIFO (First In, First Out) |
| 2.14 | B | Seul le plus grand est accessible |
| 2.15 | B | `map<string, int> m;` |
| 2.16 | A | `m["Marina"] = 123;` |
| 2.17 | B | Oui, triés par clé |
| 2.18 | D | size(), empty(), clear(), swap() + begin(), end() |
| 2.19 | C | Vide complètement le container |
| 2.20 | B | Pointeur généralisé pour parcourir |
| 2.21 | B | `vector<int>::iterator i;` |
| 2.22 | C | Itérateur APRÈS le dernier élément |
| 2.23 | B | `i->first` (clé) et `i->second` (valeur) |
| 2.24 | A | `sort(a.begin(), a.end());` |
| 2.25 | C | `a.end()` si non trouvé |

**Score /25**

## Partie 3 : Smart Pointers
| Q | Réponse | Explication |
|---|---------|-------------|
| 3.1 | B | Fuites mémoire si oubli de delete |
| 3.2 | C | `#include <memory>` |
| 3.3 | B | Gestion automatique de la mémoire |
| 3.4 | B | Un seul (possession exclusive) |
| 3.5 | B | Non, copie interdite |
| 3.6 | B | `p2 = move(p1);` |
| 3.7 | B | p1 devient invalide (nullptr) |
| 3.8 | B | Détruit l'ancien, remplace par le nouveau |
| 3.9 | B | Par référence |
| 3.10 | B | Non, passage par valeur interdit (copie impossible) |
| 3.11 | C | Plusieurs (possession partagée) |
| 3.12 | B | Oui, copie autorisée |
| 3.13 | B | Compteur de références, détruit si compteur = 0 |
| 3.14 | C | `use_count()` |
| 3.15 | B | 2 (p1 et p2 partagent) |
| 3.16 | B | Non, n'affecte pas le compteur |
| 3.17 | B | Éviter les références circulaires |
| 3.18 | B | Non, créé à partir d'un shared_ptr |
| 3.19 | B | `auto p = make_unique<int>(5);` |
| 3.20 | B | `auto p = make_shared<int>(5);` |
| 3.21 | B | Déduit automatiquement le type |
| 3.22 | B | Oui, avec move() |
| 3.23 | B | Non, impossible |
| 3.24 | B | unique_ptr |
| 3.25 | B | shared_ptr |

**Score /25**

## Questions Bonus
| Q | Réponse | Explication |
|---|---------|-------------|
| B.1 | A | 7 et 7.7 (instanciation pour int puis double) |
| B.2 | B | 2 (3 éléments - 1 = 2) |
| B.3 | B | 3 2 (LIFO: dernier entré, premier sorti) |
| B.4 | B | 1 (un seul objet partagé, détruit une fois quand use_count = 0) |
| B.5 | B | Oui, références circulaires (utiliser weak_ptr) |

**Score /5**

---

# BARÈME FINAL

**Score Total : /75**

- **68-75** : Excellent (91-100%) - Maîtrise parfaite
- **60-67** : Très bien (80-90%) - Bonne compréhension
- **53-59** : Bien (71-79%) - Compréhension solide
- **45-52** : Assez bien (60-70%) - Bases acquises
- **38-44** : Passable (50-59%) - Revoir certains points
- **< 38** : Insuffisant - Révision complète nécessaire

---

# ANALYSE DES ERREURS PAR PARTIE

## Si vous avez des erreurs en Partie 1 (Templates) :
Révisez :
- Syntaxe `template <typename T>` ou `template <class T>`
- Impossible de séparer déclaration et implémentation
- Instanciation à la compilation pour chaque type utilisé
- Paramétrage par types ET variables
- Méthodes virtuelles ne peuvent pas être templates
- Chaque paramètre doit être utilisé dans la signature

## Si vous avez des erreurs en Partie 2 (STL) :
Révisez :
- Différence containers séquentiels vs associatifs
- vector: `push_back()`, `pop_back()`, `front()`, `back()`
- deque: `push_front()`, `pop_front()` en plus
- stack (LIFO): `push()`, `pop()`, `top()`
- queue (FIFO): `push()`, `pop()`, `front()`
- map: `[]` pour accès, triée par clé
- Méthodes communes: `size()`, `empty()`, `clear()`, `swap()`
- Itérateurs: `begin()`, `end()`, `*i` pour déréférencer
- `end()` pointe APRÈS le dernier élément
- Algorithmes: `find()`, `sort()`, `count()`, `min_element()`, `max_element()`

## Si vous avez des erreurs en Partie 3 (Smart Pointers) :
Révisez :
- Smart pointers = gestion automatique de la mémoire
- `#include <memory>`
- **unique_ptr**: possession exclusive, PAS de copie, `move()` pour transférer
- Passer unique_ptr par référence (pas par valeur)
- **shared_ptr**: possession partagée, copie OK
- `use_count()` pour compteur de références
- Objet détruit quand use_count = 0
- **weak_ptr**: observe sans posséder, évite références circulaires
- Syntaxe recommandée: `make_unique<T>()` et `make_shared<T>()`
- Mot-clé `auto` pour déduction de type
- Conversions: unique_ptr → shared_ptr OK, inverse impossible

---

# CONCEPTS CLÉS À RETENIR

## Partie 1 : Templates
✓ Templates = factorisation de code générique
✓ Syntaxe: `template <typename T>` ou `template <class T>`
✓ Instanciation à la compilation pour chaque type
✓ Impossible de séparer .hpp et .cpp (tout dans .hpp)
✓ Version classique prioritaire sur version template
✓ Paramétrage par types ET variables
✓ Méthodes virtuelles ne peuvent pas être templates
✓ Classe non template peut avoir méthodes template

## Partie 2 : STL
✓ STL = Containers + Iterators + Algorithms
✓ Containers séquentiels: vector, deque, stack, queue
✓ Containers associatifs: map, set, multimap, multiset
✓ vector: ajout/suppression à la fin (`push_back`, `pop_back`)
✓ deque: ajout/suppression aux deux bouts
✓ stack (LIFO): `push()`, `pop()`, `top()`
✓ queue (FIFO): `push()`, `pop()`, `front()`
✓ map: paires clé/valeur, triées par clé, accès avec `[]`
✓ Méthodes communes: `size()`, `empty()`, `clear()`, `swap()`
✓ Itérateurs: pointeurs généralisés, `begin()`, `end()`
✓ `end()` pointe APRÈS le dernier élément
✓ Algorithmes: `find()`, `sort()`, `count()`, `min_element()`, `max_element()`

## Partie 3 : Smart Pointers
✓ Smart pointers = gestion automatique de la mémoire
✓ Include: `<memory>`
✓ **unique_ptr**: possession exclusive, copie interdite
✓ Transférer unique_ptr avec `move()`
✓ Passer unique_ptr par référence
✓ **shared_ptr**: possession partagée, copie autorisée
✓ Compteur de références: `use_count()`
✓ Objet détruit quand use_count = 0
✓ **weak_ptr**: observe sans posséder, évite cycles
✓ Syntaxe moderne: `make_unique<T>()`, `make_shared<T>()`
✓ Mot-clé `auto` pour déduction de type
✓ Conversions: unique_ptr → shared_ptr OK, inverse NON

---

# ERREURS FRÉQUENTES À ÉVITER

## Templates
❌ **Ne PAS** séparer .hpp et .cpp
❌ **Ne PAS** oublier `<typename T>` avant chaque méthode template
❌ **Ne PAS** faire de méthode virtuelle template
❌ **Ne PAS** oublier d'utiliser chaque paramètre dans la signature

## STL - Containers
❌ **Ne PAS** accéder à un container vide
❌ **Ne PAS** oublier que `end()` est APRÈS le dernier élément
❌ **Ne PAS** confondre `pop()` (supprime) et `top()` (consulte)
❌ **Ne PAS** croire que `pop()` retourne l'élément (void!)
❌ **Ne PAS** modifier un container pendant une itération

## STL - Iterators
❌ **Ne PAS** utiliser `<` pour comparer des itérateurs (utiliser `!=`)
❌ **Ne PAS** déréférencer `end()` (c'est après le dernier!)
❌ **Ne PAS** oublier de vérifier si `find()` a trouvé (`if (it != a.end())`)

## Smart Pointers
❌ **Ne PAS** copier un unique_ptr (utiliser `move()`)
❌ **Ne PAS** utiliser un unique_ptr après `move()`
❌ **Ne PAS** passer unique_ptr par valeur
❌ **Ne PAS** créer plusieurs shared_ptr indépendants sur le même objet brut
❌ **Ne PAS** oublier weak_ptr pour les références circulaires
❌ **Ne PAS** mélanger pointeurs bruts et smart pointers
❌ **Ne PAS** faire `delete` sur un smart pointer

---

# SCHÉMA RÉCAPITULATIF COMPLET

```
CHAPITRE 7 : COMPLÉMENTS C++

┌─────────────────────────────────────┐
│          TEMPLATES                  │
├─────────────────────────────────────┤
│ • Factorisation de code générique   │
│ • template <typename T>             │
│ • Instanciation à la compilation    │
│ • Tout dans le .hpp                 │
│ • Types ET variables comme params   │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│             STL                     │
├─────────────────────────────────────┤
│ CONTAINERS:                         │
│ • Séquentiels: vector, deque,       │
│   stack, queue                      │
│ • Associatifs: map, set             │
│                                     │
│ ITERATORS:                          │
│ • begin(), end()                    │
│ • Pointeurs généralisés             │
│                                     │
│ ALGORITHMS:                         │
│ • find(), sort(), count()           │
│ • min_element(), max_element()      │
└─────────────────────────────────────┘
              ↓
┌─────────────────────────────────────┐
│       SMART POINTERS                │
├─────────────────────────────────────┤
│ • unique_ptr: possession exclusive  │
│   (pas de copie, move())            │
│                                     │
│ • shared_ptr: possession partagée   │
│   (copie OK, use_count)             │
│                                     │
│ • weak_ptr: observer sans posséder  │
│   (évite cycles)                    │
│                                     │
│ • make_unique, make_shared          │
│ • Gestion automatique mémoire       │
└─────────────────────────────────────┘
```

---

# EXEMPLES DE CODE COMPLET

## Exemple 1 : Template de fonction
```cpp
template <typename T>
T maximum(T x, T y) {
    return (x > y) ? x : y;
}

int main() {
    cout << maximum(3, 5) << endl;       // 5
    cout << maximum(3.5, 2.1) << endl;   // 3.5
    return 0;
}
```

## Exemple 2 : Template de classe
```cpp
template <class T>
class Array {
private:
    T* tab;
    int nb;
public:
    Array(int n = 1) : nb(n) {
        tab = new T[nb];
    }
    ~Array() { delete[] tab; }
    T& operator[](int i) { return tab[i]; }
};

int main() {
    Array<int> a(5);
    Array<double> b(10);

    a[0] = 42;
    b[0] = 3.14;

    return 0;
}
```

## Exemple 3 : Utilisation de vector et itérateurs
```cpp
#include <vector>
#include <algorithm>

int main() {
    vector<int> a;
    a.push_back(3);
    a.push_back(1);
    a.push_back(4);
    a.push_back(1);

    // Tri
    sort(a.begin(), a.end());

    // Parcours avec itérateur
    for(auto it = a.begin(); it != a.end(); it++) {
        cout << *it << " ";  // 1 1 3 4
    }

    // Recherche
    auto found = find(a.begin(), a.end(), 3);
    if(found != a.end()) {
        cout << "Trouvé: " << *found << endl;
    }

    return 0;
}
```

## Exemple 4 : Utilisation de map
```cpp
#include <map>

int main() {
    map<string, int> ages;

    ages["Alice"] = 25;
    ages["Bob"] = 30;
    ages["Charlie"] = 22;

    // Parcours
    for(auto it = ages.begin(); it != ages.end(); it++) {
        cout << it->first << ": " << it->second << endl;
    }

    // Accès
    cout << "Bob a " << ages["Bob"] << " ans" << endl;

    return 0;
}
```

## Exemple 5 : Smart pointers
```cpp
#include <memory>

int main() {
    // unique_ptr
    auto p1 = make_unique<int>(5);
    cout << *p1 << endl;  // 5

    auto p2 = move(p1);   // Transfer
    // p1 est maintenant invalide
    cout << *p2 << endl;  // 5

    // shared_ptr
    auto s1 = make_shared<int>(10);
    auto s2 = s1;         // Partage
    cout << s1.use_count() << endl;  // 2
    cout << *s1 << " " << *s2 << endl;  // 10 10

    // Pas de delete nécessaire!
    return 0;
}
```

---

# TABLEAU DE CHOIX RAPIDE

## Quel container choisir ?

| Besoin | Container |
|--------|-----------|
| Tableau dynamique, accès rapide par index | `vector` |
| Ajout/suppression aux deux bouts | `deque` |
| LIFO (pile) | `stack` |
| FIFO (file) | `queue` |
| Accès au maximum uniquement | `priority_queue` |
| Paires clé/valeur, recherche rapide | `map` |
| Ensemble d'éléments uniques | `set` |

## Quel smart pointer choisir ?

| Besoin | Smart Pointer |
|--------|---------------|
| Possession exclusive (1 seul propriétaire) | `unique_ptr` |
| Possession partagée (plusieurs propriétaires) | `shared_ptr` |
| Observer sans posséder (éviter cycles) | `weak_ptr` |

---

# INCLUDES ESSENTIELS

```cpp
// Templates
// Pas d'include nécessaire (fonctionnalité du langage)

// STL Containers
#include <vector>       // vector
#include <deque>        // deque
#include <stack>        // stack
#include <queue>        // queue, priority_queue
#include <map>          // map, multimap
#include <set>          // set, multiset
#include <list>         // list

// STL Algorithms
#include <algorithm>    // find, sort, count, min_element, max_element

// Smart Pointers
#include <memory>       // unique_ptr, shared_ptr, weak_ptr, make_unique, make_shared
```

---

**Bon courage pour le QCM ! 🚀**
