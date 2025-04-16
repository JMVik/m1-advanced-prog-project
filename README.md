# Projet programmation avancée

## Conventions utilisées
On utilise le style de nommage "snake_case" de manière général.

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

## Map format
q;r;s;num_joueur;type;occupation

- (q, r, s) : coordonnées cubiques de la case 
- num_joueur : 0 si pas de joueur, sinon numéro du joueur > 0
- type : D=Décoration, T=Terrain
- occupation : V=Villageois, S=Soldat, K=Chevalier, T=Tour, C=Chateau, X=rien
