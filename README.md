# PathFinding Visualizer

![PathFinding Visualizer Demo](pathfinder.png)

Un outil éducatif complet pour visualiser les algorithmes de recherche de chemin. Explorez en temps réel comment les algorithmes comme A*, Dijkstra, BFS, DFS et Greedy trouvent le chemin optimal sur une grille interactive.

##  Démarrage rapide (5 minutes)

### 🐳 Avec Docker

```bash
# 1. Cloner le repository
git clone https://github.com/yourusername/pathfinding-visualizer.git
cd pathfinding-visualizer

# 2. Démarrer tous les services avec Docker Compose
docker-compose up -d --build

# 3. Ouvrir dans le navigateur
# Frontend : http://localhost:5173
# Backend API : http://localhost:8080
```

**C'est tout !** .

**Commandes utiles** :
```bash
docker-compose logs -f         # Voir les logs
docker-compose ps              # Vérifier l'état
docker-compose down            # Arrêter les services
```
---

###  Sans Docker (Installation locale)

Vous préférez l'installation classique ?

#### Étape 1 : Cloner le repository

```bash
git clone https://github.com/yourusername/pathfinding-visualizer.git
cd pathfinding-visualizer
```

#### Étape 2 : Démarrer le backend

**Windows** :
```bash
cd backend\src
build.bat
pathfinding.exe
```

**Linux/Mac** :
```bash
cd backend/src
make
./pathfinding
```

Vous devez voir : `[TIMESTAMP] Starting server on port 8080...`

Laissez ce terminal ouvert.

#### Étape 3 : Démarrer le frontend

Ouvrez un **nouveau terminal** et exécutez :

```bash
cd path-finder
npm install
npm run dev
```

#### Étape 4 : Ouvrir dans le navigateur

Naviguez vers **http://localhost:5173/**

 Vous êtes prêt à visualiser les algorithmes de pathfinding !

## Vue d'ensemble

PathFinding Visualizer est une application full-stack qui démontre le fonctionnement des différents algorithmes de pathfinding. Trois terminals actifs : regardez l'algorithme explorer les cellules en bleu, puis mettez en surbrillance le chemin final en jaune.

### Fonctionnalités principales

- **5 Algorithmes** : A*, Dijkstra, BFS, DFS, Greedy Best-First
- **Grille interactive** : Cliquez pour placer les points de départ/arrivée et dessiner des murs
- **Visualisation en temps réel** : Voyez l'exploration et le chemin final
- **Mouvement diagonal** : Option activable
- **Métriques de performance** : Temps de calcul pour chaque algorithme
- **Design responsive** : Fonctionne sur tous les appareils

##  Stack technologique

### Frontend
- **React 19** - Bibliothèque UI
- **Vite** - Build tool avec HMR
- **JavaScript/JSX** - Logique et composants
- **CSS** - Styles

### Backend
- **C++** - Algorithmes haute performance
- **HTTP/REST API** - Interface de communication
- **CORS Enabled** - Support des requêtes cross-origin

##  Structure du projet

```
PATHFINDING/
├── backend/                          # Serveur API C++ REST
│   ├── src/
│   │   ├── main.cpp                 # Implémentation serveur HTTP
│   │   ├── pathfinding.cpp          # Implémentations algorithmes
│   │   ├── pathfinding.h            # Déclarations algorithmes
│   │   ├── node.h                   # Structure données Node
│   │   ├── API.md                   # Documentation API
│   │   ├── Makefile                 # Config build (Linux/Mac)
│   │   └── build.bat                # Script build (Windows)
│   └── .gitignore
│
├── path-finder/                      # Application frontend React
│   ├── src/
│   │   ├── components/
│   │   │   ├── Node/                # Composant cellule grille
│   │   │   └── PathfindingVisualizer/ # Composant principal
│   │   ├── App.jsx                  # Composant racine
│   │   ├── main.jsx                 # Point d'entrée
│   │   └── index.css                # Styles globaux
│   ├── public/                      # Assets statiques
│   ├── package.json                 # Dépendances
│   ├── vite.config.js               # Configuration Vite
│   └── .gitignore
│
├── README.md                         # Ce fichier
└── COMMANDES.sh                      # Référence des commandes utiles
```

## Guide d'utilisation

### Votre premier pathfinding

1. **Dessiner les murs** : Cliquez sur les cellules de la grille
2. **Point de départ** : Placer le marqueur vert
3. **Point d'arrivée** : Placer le marqueur rouge
4. **Sélectionner l'algorithme** : Choisir dans la liste déroulante
5. **Cliquer "Find Path"** : Regarder l'exploration et le chemin résultat
6. **Analyser** : Comparer les temps de calcul et les chemins trouvés

### Comprendre la visualisation

- 🟩 **Vert** : Point de départ
- 🟥 **Rouge** : Point d'arrivée
- ⬛ **Noir/Mur** : Obstacles
- 🟦 **Bleu** : Cellules explorées
- 🟨 **Jaune** : Chemin final trouvé

## Algorithmes supportés

| Algorithme | Optimal | Complet | Complexité temps | Complexité espace |
|-----------|---------|---------|------------------|-------------------|
| **A\*** | ✓ | ✓ | O(b^d) | O(b^d) |
| **Dijkstra** | ✓ | ✓ | O((V+E)logV) | O(V) |
| **BFS** | ✓ | ✓ | O(V+E) | O(V) |
| **DFS** | ✗ | ✗ | O(V+E) | O(V) |
| **Greedy** | ✗ | ✗ | O(b^d) | O(b^d) |

### Descriptions détaillées

- **A\*** : Utilise l'heuristique Manhattan, trouve le chemin optimal
- **Dijkstra** : Explore toutes les distances uniformément, garantit le chemin le plus court
- **BFS** : Explore niveau par niveau, optimal pour les grilles non pondérées
- **DFS** : Explore en profondeur d'abord, aucune garantie d'optimalité
- **Greedy** : Utilise seulement l'heuristique, rapide mais pas optimal

##  API du backend

Le backend expose une API REST pour le calcul du pathfinding.

### Endpoint principal

**POST** `/pathfinding` - Calcule le pathfinding

Documentation complète disponible dans [backend/src/API.md](backend/src/API.md).

### Exemple de requête

```bash
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "A_STAR",
    "grid": [[0,1,0],[0,0,0],[1,0,0]],
    "start": [0,0],
    "end": [2,2],
    "allowDiagonal": true
  }'
```

#### Compilation manuelle
```bash
cd backend/src

# Linux/Mac
g++ -std=c++17 -O2 -o pathfinding main.cpp pathfinding.cpp

# Windows (MinGW)
g++ -std=c++17 -O2 -o pathfinding.exe main.cpp pathfinding.cpp
```