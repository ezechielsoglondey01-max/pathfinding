
# Démarrer tous les services
docker-compose up -d --build

# Voir l'état des services
docker-compose ps

# Voir les logs
docker-compose logs -f           # Tous les services
docker-compose logs -f backend   # Seulement le backend
docker-compose logs -f frontend  # Seulement le frontend

# Arrêter les services
docker-compose stop              # Arrêter sans supprimer
docker-compose down              # Arrêter et supprimer containers
docker-compose down -v           # Supprimer aussi les volumes

# Reconstruire les images
docker-compose build --no-cache

# Relancer un service spécifique
docker-compose restart backend
docker-compose restart frontend

# Exécuter une commande dans un service
docker-compose exec backend sh    # Accès shell backend
docker-compose exec frontend sh   # Accès shell frontend

# Nettoyer après utilisation
docker system prune -a           # Supprimer images/containers inutilisés



# Terminal 1 - Démarrer le backend
cd backend/src
make                    # ou: build.bat (Windows)
./pathfinding           # ou: pathfinding.exe (Windows)
# Attendez: "[TIMESTAMP] Starting server on port 8080..."


# Terminal 2 - Démarrer le frontend
cd path-finder
npm install
npm run dev
# Le navigateur s'ouvre sur http://localhost:5173



cd path-finder

# Développement
npm run dev             # Démarrer serveur dev avec HMR (Hot Module Replacement)
npm run build           # Build pour production
npm run lint            # Vérifier la qualité du code (ESLint)
npm run preview         # Prévisualiser la build production

# Nettoyage
rm -rf node_modules     # Supprimer les modules (Linux/Mac)
rmdir /s node_modules   # Supprimer les modules (Windows)
npm cache clean --force # Nettoyer le cache npm


# ⚙️ COMMANDES BACKEND
# ======================

cd backend/src

# Compilation
make                    # Linux/Mac: Compiler
build.bat               # Windows: Compiler
g++ -std=c++17 -O2 -o pathfinding main.cpp pathfinding.cpp  # Linux/Mac manuel
g++ -std=c++17 -O2 -o pathfinding.exe main.cpp pathfinding.cpp  # Windows manuel (MinGW)

# Exécution
./pathfinding           # Linux/Mac: Exécuter le serveur
pathfinding.exe         # Windows: Exécuter le serveur

# Nettoyage
make clean              # Linux/Mac: Nettoyer les fichiers build


# 🧪 TESTS AVEC CURL
# ====================

# Test basique du backend
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "A_STAR",
    "grid": [[0,0,1],[0,1,0],[0,0,0]],
    "start": [0,0],
    "end": [2,2],
    "allowDiagonal": true
  }'

# Test avec Dijkstra
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "DIJKSTRA",
    "grid": [[0,0],[0,0]],
    "start": [0,0],
    "end": [1,1],
    "allowDiagonal": false
  }'

# Test avec BFS
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "BFS",
    "grid": [[0,0,0],[1,1,0],[0,0,0]],
    "start": [0,0],
    "end": [2,2],
    "allowDiagonal": true
  }'


# ⚡ TROUBLESHOOTING
# ===================

# Le port 8080 est déjà utilisé?
# Windows:
netstat -ano | findstr :8080    # Trouver le PID
taskkill /PID <PID> /F          # Terminer le processus

# Linux/Mac:
lsof -i :8080                   # Trouver le processus
kill -9 <PID>                   # Terminer le processus

# Ou changer le port dans backend/src/main.cpp:
# const int PORT = 8081;  // Changez cette valeur
# Puis recompilez


# npm install échoue?
cd path-finder
rm -rf node_modules package-lock.json  # Linux/Mac
rmdir /s node_modules                  # Windows
npm cache clean --force
npm install


# Le backend ne compile pas?
# Windows: Installer Visual Studio Build Tools ou MinGW-w64
# Linux: sudo apt-get install build-essential
# Mac: xcode-select --install


# Impossible de se connecter au backend?
# - Vérifiez que le backend tourne: http://localhost:8080
# - Vérifiez le pare-feu
# - Sur Windows, autorisez l'application C++ dans le pare-feu


# 📊 ALGORITHMES DISPONIBLES
# ============================
# A_STAR        - Optimal, utilise heuristique (recommandé)
# DIJKSTRA      - Optimal, explore uniformément
# BFS           - Optimal pour grilles non pondérées
# DFS           - Explore en profondeur
# GREEDY        - Rapide mais pas optimal


# 🔧 CONFIGURATION
# =================

# Changer le port du backend
# Modifiez backend/src/main.cpp:
# const int PORT = 8080;  # Changez cette valeur
# Puis recompilez avec: make (ou build.bat)

# Changer les limites de la grille
# Modifiez backend/src/main.cpp:
# const int MAX_GRID_ROWS = 1000;
# const int MAX_GRID_COLS = 1000;


# 📝 GIT WORKFLOW
# ================

# Clone du repository
git clone https://github.com/yourusername/pathfinding-visualizer.git
cd pathfinding-visualizer

# Créer une branche pour une feature
git checkout -b feature/ma-feature

# Faire les changements...

# Commit et push
git add .
git commit -m "feat: ajouter ma feature"
git push origin feature/ma-feature

# Créer une Pull Request sur GitHub


# 🚀 VARIABLES D'ENVIRONNEMENT
# ==============================

# Frontend - Vite port
# npm run dev -- --port 5174

# Backend - Configuration serveur (modifiez main.cpp)
# const int PORT = 8080;
# const int MAX_GRID_ROWS = 1000;
# const int MAX_GRID_COLS = 1000;


# 📚 STRUCTURE DU PROJET
# =======================

# PATHFINDING/
# ├── README.md                    Documentation principale
# ├── COMMANDES.sh                 Ce fichier - Références de commandes
# │
# ├── path-finder/                 Frontend React
# │   ├── package.json
# │   ├── vite.config.js
# │   ├── src/
# │   │   ├── components/
# │   │   ├── App.jsx
# │   │   └── index.css
# │   └── public/
# │
# └── backend/                     Backend C++
#     └── src/
#         ├── main.cpp
#         ├── pathfinding.cpp
#         ├── pathfinding.h
#         ├── node.h
#         ├── API.md
#         ├── Makefile
#         └── build.bat


# ✅ CHECKLIST DE DÉMARRAGE
# ===========================

# [ ] Node.js 16+ installé: node --version
# [ ] npm 8+ installé: npm --version
# [ ] Compilateur C++ installé (g++, MSVC, clang)
# [ ] Repository cloné
# [ ] Backend compilé avec: make ou build.bat
# [ ] Frontend npm install exécuté
# [ ] Backend lancé sur port 8080
# [ ] Frontend lancé sur port 5173
# [ ] Application ouverte sur http://localhost:5173


# 💡 CONSEILS DÉVELOPPEMENT
# ==========================

# Pour voir les logs du backend:
./pathfinding           # Les logs s'affichent en temps réel

# Pour déboguer le frontend:
# Ouvrir DevTools du navigateur: F12 ou Ctrl+Shift+I
# Onglet Console pour les erreurs
# Onglet Network pour surveiller les requêtes API

# Pour déboguer les requêtes API:
# Utilisez Postman ou ThunderClient (extensions VS Code)
# Testez les endpoints avec curl (voir section TESTS)

# Pour benchmarker les performances:
# Modifiez la taille de la grille dans le frontend
# Comparez les temps de calcul entre algorithmes
# Utilisez les DevTools (Performance tab)


# 🔍 COMMANDES UTILES SUPPLÉMENTAIRES
# =====================================

# Lister les processus écoutant sur les ports
# Linux/Mac:
lsof -i -P -n | grep LISTEN

# Windows:
netstat -tuln | findstr LISTENING

# Vérifier l'état du git
git status

# Voir les commits récents
git log --oneline -5

# Annuler les changements non committés
git checkout -- .

# Voir les différences entre branches
git diff main..feature/ma-feature


echo "✨ PathFinding Visualizer - Prêt à développer!"
echo "Pour plus d'infos, lisez README.md"
