
# 🧮 Templates et généricité

## 📘 Description

Ce document regroupe plusieurs projets C++ illustrant l’usage avancé des templates, de la surcharge d’opérateurs, des concepts modernes, et de la gestion dynamique :

- Conteneur dynamique générique avec itérateurs

- Tri générique avec comparateurs et contraintes de type

- Calcul matriciel avec surcharge d’opérateurs

- Structure de pile avec gestion mémoire et exceptions personnalisées

## 📂 Project Structure
````
projets/
├── ConteneurDynamiqueGeneriqueIterateurPersonnalise/
│   └── ConteneurDynamiqueGeneriqueIterateurPersonnalise.cpp
├── FoncteurGeneriqueTriContraintes/
│   └── FoncteurGeneriqueTriContraintes.cpp
├── MatriceGenerique/
│   └── MatriceGenerique.cpp
├── PileGeneriqueSecurisee/
│   └── PileGeneriqueSecurisee.cpp
└── README.md
````


## ⚙️ Features

### **1.** ArrayDyn – Conteneur générique dynamique avec itérateur
Classe template ArrayDyn<T>
- Attributs privés : T* data, size_t capacite, size_t taille

Constructeurs :

- ArrayDyn() : initialise un conteneur vide

- ArrayDyn(size_t) : initialise avec capacité donnée

- ArrayDyn(const ArrayDyn&) : copie profonde

- Surcharge operator= : copie profonde avec libération mémoire

Méthodes :

- push_back(const T&) : ajoute un élément

- pop_back() : supprime le dernier élément

- operator[](size_t) : accès sécurisé aux éléments

- size() : retourne le nombre d’éléments

- begin() / end() : retourne des itérateurs personnalisés

Classe interne Iterator
- Attribut privé : T* ptr

- Surcharge operator*, operator++, operator--, operator!= : navigation dans le conteneur

Classe Point
- Attributs privés : x, y

- Constructeur Point(int, int)

- Surcharge operator<< : affichage formaté

Fonction main()
- Tests avec ArrayDyn<int>, ArrayDyn<string>, ArrayDyn<Point>

- Affichage des contenus via boucle for(auto&)

### **2.** TriGenerique – Algorithme QuickSort avec concepts et comparateurs
Concept Sortable
- Définit les types acceptant l’opérateur <

- Structures Asc<T> et Desc<T>
- Surcharge operator() : retourne a < b ou a > b selon le sens du tri

- Fonction template quickSort(vector<T>&, Comp)
Implémentation récursive du tri rapide

- Utilise un pivot central et trois sous-vecteurs : left, equal, right

- Compatible avec tout type Sortable

Structure Point
- Attributs x, y

- Surcharge <, >, << pour tri et affichage

- Fonction afficher(vector<T>)
Affiche les éléments d’un vecteur

Fonction main()
- Tri de vecteurs int, string, Point

- Tests en ordre croissant et décroissant

### **3.** Matrice – Calcul matriciel générique avec surcharge
Classe template Matrice<T, N, M>
- Attribut privé : T data[N][M]

Constructeurs :

- Par défaut : initialise à zéro

- Avec initializer_list : initialise les valeurs

Surcharge des opérateurs :

- operator+ : addition élément par élément

- operator- : soustraction élément par élément

- operator* : produit matriciel compatible

- operator() : accès sécurisé aux éléments

- operator<< : affichage formaté

Fonction main()
- Création et affichage de matrices int et double

- Tests d’addition, soustraction, multiplication

### **4.** Stack – Structure de pile générique avec exceptions
Classes d’exception StackOverflow, StackUnderflow
Héritent de runtime_error

- Constructeurs personnalisés avec message explicite

Classe template Stack<T>
- Attributs privés : size_t capacity, size_t topIndex, unique_ptr<T[]> data

Constructeurs :

- Par défaut avec capacité

- Par plage d’itérateurs

Méthodes :

- push(const T&) : ajoute un élément

- pop() : retire le sommet

- peek() : retourne le sommet

- empty() / size() / getCapacity() : informations sur la pile

Fonction main()
- Test avec Stack<int> : insertion, suppression, dépassement

- Test avec initialisation via tableau

- Test avec objets lourds (BigObject) pour vérification mémoire
## 🖥️ Example Execution


###   Conteneur dynamique générique avec itérateur personnalisé :

###  Matrice générique + opérateurs arithmétiques : 

###  Pile générique sécurisée avec std::unique_ptr :

### Foncteur générique de tri avec contraintes C++20 (concepts) :

## 💡 Concepts Practiced

- Templates génériques et contraintes modernes (concepts)

- Surcharge d’opérateurs (+, -, *, <<, [], ())

- Itérateurs personnalisés

- Gestion dynamique de mémoire (unique_ptr)

- Exceptions personnalisées pour robustesse
## 🧑‍💻 Author

- 👤 Agouram Hassan
- 🏫 Programmation orientée objet : C++
- 🎓 Instructor	Mr.LACHGAR
- 📅 01	novembre 2025
