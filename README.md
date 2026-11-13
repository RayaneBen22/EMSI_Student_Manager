# EMSI Student Manager

Application console en C++17 pour ajouter, afficher, rechercher, modifier et supprimer des étudiants.

## Compilation et lancement

Ouvrez `EMSI Student Manager C++.cbp` dans Code::Blocks avec un compilateur compatible C++17, ou exécutez ces commandes à la racine du dépôt.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o emsi_student_manager
./emsi_student_manager
```

L'application charge `etudiants.txt` depuis le répertoire courant et le met à jour après chaque ajout, modification ou suppression. Les sauvegardes de la version C sont compatibles.
