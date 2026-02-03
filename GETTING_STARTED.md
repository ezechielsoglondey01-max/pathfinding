# 📚 Guide de Démarrage - PathFinding Visualizer

Bienvenue! Vous trouverez ci-dessous la structure complète du projet et les fichiers importants.

## 🚀 Commencer en 5 minutes

→ **Commencez par:** [QUICKSTART.md](QUICKSTART.md)

Suivez ce guide pour avoir le projet en cours d'exécution en 5 minutes.

## 📖 Documentation Principale

### Pour les Nouveaux Utilisateurs
- 📄 [README.md](README.md) - Vue d'ensemble du projet, features, stack technique
- 📄 [QUICKSTART.md](QUICKSTART.md) - Configuration rapide (5 min)

### Pour les Contributeurs
- 📄 [CONTRIBUTING.md](CONTRIBUTING.md) - Comment contribuer
- 📄 [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md) - Règles de la communauté
- 📄 [CHANGELOG.md](CHANGELOG.md) - Historique des versions

### Pour les Développeurs
- 📄 [SETUP.md](SETUP.md) - Guide complet du backend
- 📄 [backend/README.md](backend/README.md) - Aperçu du backend
- 📄 [path-finder/README.md](path-finder/README.md) - Aperçu du frontend
- 📄 [backend/src/API.md](backend/src/API.md) - Documentation complète de l'API

### Références
- 📄 [PROJECT_FILES.md](PROJECT_FILES.md) - Description de tous les fichiers
- 📄 [COMMANDS_REFERENCE.sh](COMMANDS_REFERENCE.sh) - Référence des commandes
- 📄 [GITHUB_SETUP.md](GITHUB_SETUP.md) - Instructions pour pousser sur GitHub

## 📁 Structure du Projet

```
PATHFINDING/
│
├── 📚 Documentation
│   ├── README.md                    ← Commencez ici!
│   ├── QUICKSTART.md               ← 5 min setup
│   ├── SETUP.md                    ← Guide détaillé
│   ├── CONTRIBUTING.md             ← Comment contribuer
│   ├── CODE_OF_CONDUCT.md          ← Règles communauté
│   ├── CHANGELOG.md                ← Historique versions
│   ├── PROJECT_FILES.md            ← Références fichiers
│   ├── COMMANDS_REFERENCE.sh       ← Commandes utiles
│   ├── GITHUB_SETUP.md             ← Setup GitHub
│   └── GITHUB_CHECKLIST.md         ← Checklist final
│
├── ⚙️ Configuration
│   ├── LICENSE                     ← Licence MIT
│   ├── .gitignore                  ← Git ignore (racine)
│   └── .github/                    ← GitHub config
│       ├── pull_request_template.md
│       ├── LABELS.md
│       └── ISSUE_TEMPLATE/
│           ├── bug_report.md
│           ├── feature_request.md
│           └── question.md
│
├── 🎨 Frontend (React)
│   └── path-finder/
│       ├── README.md
│       ├── package.json
│       ├── vite.config.js
│       ├── eslint.config.js
│       ├── .gitignore
│       ├── index.html
│       ├── src/
│       │   ├── main.jsx
│       │   ├── App.jsx
│       │   ├── index.css
│       │   ├── App.css
│       │   └── components/
│       │       ├── Node/
│       │       └── PathfindingVisualizer/
│       └── public/
│
└── 🔧 Backend (C++)
    └── backend/
        ├── README.md
        ├── .gitignore
        └── src/
            ├── API.md
            ├── main.cpp
            ├── pathfinding.cpp
            ├── pathfinding.h
            ├── node.h
            ├── Makefile
            └── build.bat
```

## 🎯 Points d'Entrée

### Je suis nouveau (n'importe quel rôle)
```
1. Lire: README.md
2. Suivre: QUICKSTART.md
```

### Je veux contribuer
```
1. Lire: README.md
2. Lire: CONTRIBUTING.md
3. Lire: CODE_OF_CONDUCT.md
4. Commencer: Créer une branche et faire des changements
```

### Je veux développer le frontend
```
1. Lire: path-finder/README.md
2. Naviguer: cd path-finder
3. Installer: npm install
4. Démarrer: npm run dev
```

### Je veux développer le backend
```
1. Lire: SETUP.md
2. Naviguer: cd backend/src
3. Compiler: make (ou build.bat sur Windows)
4. Démarrer: ./pathfinding
```

### Je veux push sur GitHub
```
1. Lire: GITHUB_SETUP.md
2. Vérifier: GITHUB_CHECKLIST.md
3. Suivre les étapes: git init, commit, push
```

## ✨ Algorithmes Supportés

| Algorithme | Type | Optimal | Complétude |
|-----------|------|---------|-----------|
| **A\*** | Informé | ✓ | ✓ |
| **Dijkstra** | Non-informé | ✓ | ✓ |
| **BFS** | Non-informé | ✓ | ✓ |
| **DFS** | Non-informé | ✗ | ✗ |
| **Greedy** | Informé | ✗ | ✗ |

## 🛠️ Stack Technique

### Frontend
- React 19
- Vite (build tool)
- JavaScript/JSX
- CSS

### Backend
- C++
- REST API HTTP
- JSON

## 📝 Fichiers Clés Expliqués

| Fichier | Utilisé par | Contient |
|---------|-----------|----------|
| README.md | Tous | Vue d'ensemble, features, liens |
| QUICKSTART.md | Utilisateurs nouveaux | Setup en 5 min |
| SETUP.md | Développeurs backend | Guide complet backend |
| CONTRIBUTING.md | Contributeurs | Comment contribuer |
| package.json | Frontend | Dépendances npm |
| Makefile/build.bat | Backend | Scripts de compilation |
| .gitignore | Git | Fichiers à ignorer |
| API.md | Développeurs API | Documentation API complète |

## ⌚ Temps Estimés

| Activité | Temps |
|----------|------|
| Lire README | 5 min |
| QUICKSTART complet | 5 min |
| Lire SETUP.md | 15 min |
| Compiler backend | 1-2 min |
| Installer frontend | 2-3 min |
| Créer PR | 30 min - 2h |

## 🔗 Liens Importants

- [README complet](README.md)
- [QUICKSTART (5 min)](QUICKSTART.md)
- [Guide détaillé (SETUP)](SETUP.md)
- [API Documentation](backend/src/API.md)
- [Contributing Guide](CONTRIBUTING.md)
- [GitHub Setup](GITHUB_SETUP.md)

## 💡 Conseils

1. **Première fois?** → Commencez par QUICKSTART.md
2. **Questions?** → Vérifiez PROJECT_FILES.md
3. **Besoin de commandes?** → Consultez COMMANDS_REFERENCE.sh
4. **Prêt pour GitHub?** → Suivez GITHUB_SETUP.md
5. **Checklist final?** → Voir GITHUB_CHECKLIST.md

## ✅ Avant de Commencer

Assurez-vous d'avoir:
- **Node.js 16+** (frontend)
- **npm 8+** (frontend)
- **C++ Compiler** (backend: g++, clang, ou MSVC)
- **Git** (pour le versioning)

## 🎉 Prêt à Commencer?

→ [Accédez à QUICKSTART.md](QUICKSTART.md)

---

**Bienvenue dans PathFinding Visualizer! 🚀**

Pour toute question, consultez la documentation appropriée ou ouvrez une issue sur GitHub.
