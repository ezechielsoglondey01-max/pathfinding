#!/usr/bin/env bash
# This file is just documentation - not executed

# PathFinding Visualizer - Quick Reference
# ==========================================

# QUICK START (5 minutes)
# =====================

# 1. Backend Setup (Terminal 1)
cd backend/src
make                    # or: build.bat (Windows)
./pathfinding           # or: pathfinding.exe (Windows)
# Wait for: "Starting server on port 8080..."

# 2. Frontend Setup (Terminal 2)
cd path-finder
npm install
npm run dev
# Browser opens to http://localhost:5173

# DEVELOPMENT COMMANDS
# ====================

# Frontend
cd path-finder
npm run dev             # Start dev server with HMR
npm run build           # Build for production
npm run lint            # Check code quality
npm run preview         # Preview production build

# Backend
cd backend/src
make                    # Linux/Mac: Compile
build.bat               # Windows: Compile
./pathfinding           # Linux/Mac: Run server
pathfinding.exe         # Windows: Run server
make clean              # Linux/Mac: Clean build files

# TESTING
# =======

# Test backend with curl
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "A_STAR",
    "grid": [[0,0,1],[0,1,0],[0,0,0]],
    "start": [0,0],
    "end": [2,2],
    "allowDiagonal": true
  }'

# DOCUMENTATION
# ==============

# Main: README.md               (Start here!)
# Quick: QUICKSTART.md          (5 min setup)
# Detailed: SETUP.md            (Complete guide)
# Backend: backend/src/API.md   (API reference)
# Frontend: path-finder/README.md
# Contributing: CONTRIBUTING.md
# Code style: CONTRIBUTING.md > Code Style section

# GIT WORKFLOW
# ============

git clone https://github.com/username/pathfinding-visualizer.git
cd pathfinding-visualizer

# Create feature branch
git checkout -b feature/my-feature

# Make changes...

# Commit and push
git add .
git commit -m "feat: add my feature"
git push origin feature/my-feature

# Create Pull Request on GitHub

# TROUBLESHOOTING
# ===============

# Port 8080 already in use?
# Change in backend/src/main.cpp: const int PORT = 8081;

# npm install fails?
# rm -rf node_modules package-lock.json && npm install

# Backend won't compile?
# - Install g++ or Visual Studio Build Tools
# - Linux: sudo apt-get install build-essential

# Can't connect to backend?
# - Ensure backend running: http://localhost:8080
# - Check firewall
# - Try curl to test connection

# DIRECTORY STRUCTURE
# ===================

# PATHFINDING/
# ├── README.md                    Main documentation
# ├── QUICKSTART.md                5 min setup
# ├── SETUP.md                     Detailed guide
# ├── CONTRIBUTING.md              How to contribute
# ├── CHANGELOG.md                 Version history
# ├── CODE_OF_CONDUCT.md           Community guidelines
# ├── LICENSE                      MIT License
# │
# ├── path-finder/                 React Frontend
# │   ├── package.json
# │   ├── vite.config.js
# │   ├── src/
# │   └── public/
# │
# └── backend/                     C++ Backend
#     └── src/
#         ├── main.cpp
#         ├── pathfinding.cpp
#         ├── API.md
#         ├── Makefile
#         └── build.bat

# SUPPORTED ALGORITHMS
# ====================

# A_STAR        - Optimal, uses heuristic (recommended)
# DIJKSTRA      - Optimal, explores uniformly
# BFS           - Optimal for unweighted grids
# DFS           - Explores depth-first
# GREEDY        - Fast but not optimal

# ENVIRONMENT
# ===========

# Frontend: Node.js 16+, npm 8+
# Backend: C++ compiler (g++, clang, MSVC)

echo "For complete setup, read QUICKSTART.md"
