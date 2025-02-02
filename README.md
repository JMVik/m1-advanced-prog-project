# Projet programmation avancée

## Conventions utilisées
On utilise le style de nommage "camelCase" de manière général.
### Noms des méthodes
- Pour les méthodes private, on utilise le style de nommage "camelCase".
- Pour les méthodes public et protected, on utilise le style de nommage "PascalCase".

### Noms des variables
- Pour une variable membre d'une classe, on utilise le préfixe `m_`.
- Pour une variable statique, on utilise le préfixe `s_`.
- Pour une variable globale, on utilise le préfixe `g_`.
- Pour une variable locale, aucun préfixe. 

### Include
- On utilise les guillemets pour les includes de fichiers locaux avec le chemin **absolu**.
- On utilise les chevrons pour les includes de fichiers système ou de bibliothèques.

### Pointeurs
On n'utilise pas de pointeurs nus, on utilise des pointeurs intelligents (std::unique_ptr, std::shared_ptr, std::weak_ptr).

## How to build
```sh
mkdir -p build
cd build
cmake ..
cmake --build .
./ProgAvancee
```