# Project Files Reference

Quick reference guide for important project configuration and documentation files.

## Root Directory Files

### Documentation
- **README.md** - Main project documentation with overview, features, and quick links
- **QUICKSTART.md** - 5-minute quick start guide for immediate setup
- **SETUP.md** - Detailed backend setup and development guide
- **CONTRIBUTING.md** - Guidelines for contributing to the project
- **CODE_OF_CONDUCT.md** - Community code of conduct and expectations
- **CHANGELOG.md** - Version history and planned features
- **LICENSE** - MIT license for the project

### Configuration
- **.gitignore** - Git files to ignore (root level)

## Frontend (path-finder/)

### Configuration Files
- **package.json** - Node.js dependencies and npm scripts
- **vite.config.js** - Vite build configuration
- **eslint.config.js** - ESLint code quality rules
- **.gitignore** - Frontend-specific git ignore rules

### Source Code
- **index.html** - HTML entry point
- **src/main.jsx** - React app entry point
- **src/App.jsx** - Root React component
- **src/components/** - React components
  - **Node/** - Individual grid cell component
  - **PathfindingVisualizer/** - Main visualizer component

### Styles
- **src/index.css** - Global styles
- **src/App.css** - App-level styles
- **src/components/**/*.css - Component-specific styles

### Public Assets
- **public/** - Static files (favicons, images, etc.)

### Documentation
- **README.md** - Frontend-specific documentation

## Backend (backend/src/)

### Source Code
- **main.cpp** - HTTP server and request handling
- **pathfinding.cpp** - Algorithm implementations
- **pathfinding.h** - Header file with type definitions
- **node.h** - Node data structure for algorithms

### Build Configuration
- **Makefile** - Linux/Mac build configuration
- **build.bat** - Windows build script

### Documentation
- **API.md** - Complete REST API documentation

### Git Configuration
- **.gitignore** - Backend-specific git ignore rules

## Important npm Scripts (Frontend)

From `package.json`:

```json
{
  "dev": "vite",           // Start dev server
  "build": "vite build",   // Build for production
  "lint": "eslint .",      // Run ESLint
  "preview": "vite preview"// Preview production build
}
```

Run with: `npm run <script>`

## Important Build Commands (Backend)

### Linux/Mac
```bash
cd backend/src
make              # Compile using Makefile
./pathfinding     # Run the server
```

### Windows
```bash
cd backend\src
build.bat         # Compile using batch script
pathfinding.exe   # Run the server
```

## Project Structure Summary

```
PATHFINDING/
├── 📄 README.md                      # Main documentation
├── 📄 QUICKSTART.md                  # Quick start guide
├── 📄 SETUP.md                       # Backend setup guide
├── 📄 CONTRIBUTING.md                # Contribution guidelines
├── 📄 CODE_OF_CONDUCT.md             # Community guidelines
├── 📄 CHANGELOG.md                   # Version history
├── 📄 LICENSE                        # MIT License
├── 📄 .gitignore                     # Root git ignore
│
├── 📁 path-finder/                   # React Frontend
│   ├── 📄 README.md
│   ├── 📄 package.json
│   ├── 📄 vite.config.js
│   ├── 📄 eslint.config.js
│   ├── 📄 .gitignore
│   ├── 📄 index.html
│   ├── 📁 src/
│   │   ├── main.jsx
│   │   ├── App.jsx
│   │   ├── index.css
│   │   ├── App.css
│   │   └── components/
│   │       ├── Node/
│   │       └── PathfindingVisualizer/
│   ├── 📁 public/
│   └── 📁 node_modules/ (not in git)
│
└── 📁 backend/                       # C++ Backend
    └── src/
        ├── 📄 README.md (via SETUP.md)
        ├── 📄 API.md
        ├── 📄 main.cpp
        ├── 📄 pathfinding.cpp
        ├── 📄 pathfinding.h
        ├── 📄 node.h
        ├── 📄 Makefile
        ├── 📄 build.bat
        └── 📄 .gitignore
```

## Getting Started

1. **First time?** → Read [QUICKSTART.md](QUICKSTART.md)
2. **Want to contribute?** → Read [CONTRIBUTING.md](CONTRIBUTING.md)
3. **Need backend help?** → Read [SETUP.md](SETUP.md)
4. **API questions?** → Check [backend/src/API.md](backend/src/API.md)
5. **Frontend questions?** → Check [path-finder/README.md](path-finder/README.md)

## File Purposes at a Glance

| File | Purpose |
|------|---------|
| README.md | Main entry point, overview |
| QUICKSTART.md | Get running in 5 minutes |
| SETUP.md | Detailed backend setup |
| CONTRIBUTING.md | How to contribute |
| CODE_OF_CONDUCT.md | Community standards |
| CHANGELOG.md | Release notes & history |
| LICENSE | Legal licensing |
| package.json | Frontend dependencies |
| vite.config.js | Frontend build config |
| eslint.config.js | Code quality rules |
| Makefile/build.bat | Backend compilation |
| API.md | Backend API specification |
| .gitignore | Files to exclude from git |

## Tips

- Always read QUICKSTART.md first if you're new
- Check .gitignore files to understand what's tracked
- Use npm scripts for frontend development
- Use Makefile/build.bat for backend compilation
- See CONTRIBUTING.md before submitting PRs
