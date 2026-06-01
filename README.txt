# Qt Calculator (C++)

Calculatrice graphique développée en C++ avec le framework Qt.  
Ce projet a été réalisé dans un objectif d’apprentissage du C++ et de la création d’interfaces graphiques avec Qt.

---

## 🧠 Objectif du projet

Ce projet a été conçu pour :

- Apprendre le C++ dans un contexte applicatif réel
- Découvrir le framework Qt (Widgets, signals/slots)
- Implémenter un moteur de calcul d’expressions arithmétiques
- Comprendre la gestion de la priorité des opérateurs
- Manipuler des chaînes de caractères complexes en C++

---

## ⚙️ Fonctionnalités

- Interface graphique réalisée avec Qt Widgets
- Saisie d’expressions via boutons
- Opérations supportées :
  - Addition (+)
  - Soustraction (-)
  - Multiplication (*)
  - Division (/)
- Gestion des parenthèses (traitement par blocs)
- Évaluation d’expressions arithmétiques

---

## 🧮 Moteur de calcul

Le moteur de calcul est basé sur une approche en plusieurs étapes :

- Découpage de l’expression en blocs
- Traitement des sous-expressions entre parenthèses
- Gestion manuelle de la priorité des opérateurs
- Évaluation progressive de l’expression

⚠️ Cette approche fonctionne correctement pour des expressions simples et certaines expressions avec parenthèses, mais elle n’est pas basée sur un parseur récursif complet (type AST).

---

## 🧪 Exemples d’expressions

Le projet supporte notamment :

- `2+3*4`
- `(2+3)*4`
- `10/2+3`
- `(8+2)*5`

⚠️ Les expressions fortement imbriquées peuvent ne pas être correctement interprétées selon leur complexité.

---

## 🛠️ Technologies utilisées

- C++
- Qt (Qt Widgets)
- QVector / QString
- Gestion des événements (signals/slots)

---

## 🧱 Architecture du projet

Le projet est structuré en deux parties principales :

### 1. Interface graphique
- Création de la fenêtre principale avec Qt
- Gestion des boutons et des événements utilisateur
- Affichage de l’expression et du résultat

### 2. Logique de calcul
- Parsing manuel de l’expression
- Traitement des opérateurs
- Gestion des parenthèses par extraction de blocs
- Évaluation progressive du résultat

---

## 🚀 Compilation & exécution

### Prérequis

- Qt 6.x (ou Qt 5.x)
- Compilateur C++ (g++ / clang)
- Qt Creator recommandé

### Environnement de développement

Le projet a été développé avec :

- VS Code + Make (phase initiale)
- Qt Creator (debug et exécution, notamment sous Ubuntu / Wayland)

Qt Creator a été utilisé pour simplifier le debug et assurer une exécution stable de l’application.

### Étapes

1. Ouvrir le projet dans Qt Creator
2. Configurer un kit Qt Desktop
3. Compiler le projet
4. Lancer l’application

---

## 🐧 Environnement

- OS : Ubuntu (Wayland)
- IDE principal : Qt Creator
- IDE secondaire : Visual Studio Code
- Build system : Make / Qt build system

---

## 📚 Ce que j’ai appris

- Programmation en C++ appliquée à un projet concret
- Utilisation de Qt Widgets
- Gestion des événements (signals/slots)
- Manipulation de chaînes complexes
- Implémentation d’un moteur de calcul simple
- Organisation progressive d’un algorithme de parsing

---

## 🔧 Améliorations possibles

- Refactorisation du moteur de calcul en modules séparés
- Implémentation d’un parseur plus robuste (AST)
- Ajout de tests unitaires
- Amélioration de la gestion des erreurs utilisateur
- Optimisation de la lisibilité et de la structure du code

---

## 👤 Auteur

Projet réalisé dans un cadre d’apprentissage du C++ et de Qt.
