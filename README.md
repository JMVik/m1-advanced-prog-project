# Projet programmation avancée

Équipe : Toussaint Jean-Matthieu (N°22101568) & Schoefolt Guillaume (N°21803103)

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
./Konkr
```

## Map format
q;r;s;num_joueur;type;occupation

- (q, r, s) : coordonnées cubiques de la case 
- num_joueur : 0 si pas de joueur, sinon numéro du joueur > 0
- type : D=Décoration, T=Terrain
- occupation : V=Villageois, S=Soldat, K=Chevalier, T=Tour, C=Chateau, X=rien

## Fonctionnalités
- [x] Jeu tour par tour
- [x] Une version multijoueur 
    - [x] Pas d'IA pour les ennemis
    - [x] Bandits autonomes (déplacements aléatoires de distance 1)
- [x] Une grille hexagonale
    - [x] Chargement d’un fichier ASCII
    - [x] Coloration par faction
    - [x] Path finding / flooding pour voir si un territoire est connecté à sa ville
- [x] Les bâtiments et les troupes
    - [x] Avec l’ordre de puissance
    - [x] Avec la protection
    - [x] Avec la fusion pour promouvoir les troupes
- [x] Le revenu et le paiement des salaires
    - [x] Avec la mutinerie pour les troupes impayées
- [x] Sélection au clic et clavier
- [x] Animations basiques des troupes
- [x] Drag & drop
- [x] Options de rewind
- [x] Créer un éditeur pour créer, modifier, et enregistrer des cartes

## Architecture
Nous nous sommes inspirés de l'architecture de *Unity* avec les *SceneObjects* et les événements (`on_enter()`, `update()`, `draw()` ...). On s'est aussi inspiré de l'architecture de *Qt* pour la gestion de toute la partie *interface utilisateur* (`GuiLayout`, `GuiWidget`, `GuiButton`, `GuiText`, etc.).

- `src/Engine` : le code du moteur de jeu (encapsulation de la SDL2)
    - `src/Engine/Ui` : le code de l'interface utilisateur (inspiré de *Qt*)
    - `src/Engine/Math` : le code des principes mathématiques simples (`Vector2`, `Vector3`, `Rect`, ...)
    - `src/Engine/Managers` : le code des *Managers* tel que le `ResourceManager`, `SceneManager`, `WindowManager` ...
    - `src/Engine/Scenes` : le code de la scène de jeu (inspiré de *Unity*) et de la *SceneObject*
    - `src/Engine/Inputs` : le code de la gestion des entrées (clavier, souris)
    - `src/Engine/Events` : le code de la gestion des événements 
- `src/Konkr` : le code du jeu se basant sur le moteur de jeu
    - `src/Konkr/Hex` : le code de la grille hexagonale / map / hexagone
    - `src/Konkr/Models` : le code des modèles (villageois, soldats, chevaliers, etc.)
    - `src/Konkr/Scenes` : le code des scènes de jeu (`MenuScene`, `GameScene`, `EditorScene`)
    - `src/Konkr/Widgets` : le code des *custom* widgets pour le jeu
    - `src/Konkr/Managers` : différents *Managers* (des *SceneObject*)

## Améliorations possibles
- Écran de sélection de joueur 
- Améliorer les graphismes (textures, animations, interface utilisateur...)
- Ajout des camps de bandits
- Séparer l'économie des joueurs selons les capitales
- Jouer en réseau (avec la librairie *SDL_Net*)