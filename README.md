🏦 Bank System C++ – Gestion des Clients

Ce projet est une application console en C++ qui simule un mini-système bancaire.
Elle permet de gérer les comptes clients, réaliser des opérations bancaires et stocker les données dans un fichier texte (Clients.txt).

✨ Fonctionnalités principales
👤 Gestion des Clients

➕ Ajouter un client

📋 Afficher tous les clients

🔍 Rechercher un client

✏️ Modifier les informations d’un client

🗑️ Supprimer un client

💵 Transactions Bancaires

💰 Déposer de l’argent

💸 Retirer de l’argent

📊 Afficher le total des soldes

🧾 Liste des transactions

📂 Format du fichier Clients.txt

Chaque client est enregistré comme ceci :

numeroCompte#//#codePin#//#nomClient#//#numeroTele#//#solde


Exemple :

A100#//#1234#//#Ahmed Karim#//#0654321987#//#1500.75

🧱 Structure interne
🧩 Structure sClient
struct sClient {
    string numeroCompte;
    string codePin;
    string nomClient;
    string numeroTele;
    double solde;
    bool MarkClient = false;
};

💾 Gestion du fichier

Lecture automatique des clients au démarrage

Conversion ligne → client et client → ligne

Réécriture complète du fichier après suppression / mise à jour

🧭 Menus du programme
📌 Menu Principal

1️⃣ Liste des clients

2️⃣ Ajouter un client

3️⃣ Supprimer un client

4️⃣ Modifier un client

5️⃣ Trouver un client

6️⃣ Menu des transactions

7️⃣ Quitter

📌 Menu Transactions

1️⃣ Déposer

2️⃣ Retirer

3️⃣ Total des soldes

4️⃣ Retour

🛠️ Technologies

C++

fstream (gestion des fichiers)

vector (liste dynamique)

iomanip (tableaux formatés)

Fonctions modulaires

▶️ Exécution
🔧 Compilation
g++ main.cpp -o BankApp

▶️ Lancement
./BankApp


Le fichier Clients.txt sera créé automatiquement s’il n’existe pas.

🎯 Objectifs du projet

Maîtriser la gestion des fichiers en C++

Appliquer la logique CRUD

Manipuler les structures et vecteurs

Développer un vrai mini-projet professionnel

S’entraîner à l’écriture de code propre et modulaire
