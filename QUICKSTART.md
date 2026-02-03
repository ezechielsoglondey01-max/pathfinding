# Quick Start Guide

Get PathFinding Visualizer running in 5 minutes!

## Prerequisites Check

Make sure you have:
- **Node.js 16+** - [Download](https://nodejs.org/)
- **npm 8+** - Comes with Node.js
- **C++ Compiler**:
  - Windows: Visual Studio Build Tools or MinGW
  - Linux: `sudo apt-get install build-essential`
  - Mac: Xcode Command Line Tools

## Step 1: Clone the Repository

```bash
git clone https://github.com/yourusername/pathfinding-visualizer.git
cd pathfinding-visualizer
```

## Step 2: Start the Backend

**Windows:**
```bash
cd backend\src
build.bat
pathfinding.exe
```

**Linux/Mac:**
```bash
cd backend/src
make
./pathfinding
```

You should see:
```
[TIMESTAMP] Starting server on port 8080...
```

Keep this terminal running.

## Step 3: Start the Frontend

Open a **new terminal** and run:

```bash
cd path-finder
npm install
npm run dev
```

You'll see output like:
```
  VITE v5.x.x  ready in XXX ms

  ➜  Local:   http://localhost:5173/
  ➜  press h to show help
```

## Step 4: Open in Browser

Click the link or navigate to **http://localhost:5173/**

🎉 You're ready to visualize pathfinding algorithms!

## First Run

1. **Draw walls** by clicking on grid cells
2. **Place start point** (green marker)
3. **Place end point** (red marker)
4. **Select an algorithm** from the dropdown
5. **Click "Find Path"** to see it in action

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Backend won't compile | Install C++ compiler or Visual Studio Build Tools |
| `npm install` fails | Delete `node_modules/`, run `npm cache clean --force`, retry |
| Port 8080 in use | Change backend port in `backend/src/main.cpp` |
| Port 5173 in use | Vite will auto-increment to 5174, 5175, etc. |
| Backend connection refused | Check if backend is running on http://localhost:8080 |

## Next Steps

- Read full documentation in [README.md](README.md)
- Check [API documentation](backend/src/API.md) for backend endpoints
- See [SETUP.md](SETUP.md) for detailed setup instructions
- Review [CONTRIBUTING.md](CONTRIBUTING.md) to contribute

---

**Need help?** Check the troubleshooting section or open an issue on GitHub!
