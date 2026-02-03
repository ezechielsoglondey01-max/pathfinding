# PathFinding Visualizer

A full-stack pathfinding algorithm visualizer featuring interactive grid-based visualization with multiple algorithm implementations.

## Overview

PathFinding Visualizer is an educational tool that demonstrates how different pathfinding algorithms work. Watch in real-time as algorithms like A*, Dijkstra, BFS, DFS, and Greedy explore a grid to find the optimal path from start to destination.

### Key Features

- **Multiple Algorithms**: A* Search, Dijkstra's Algorithm, Breadth-First Search (BFS), Depth-First Search (DFS), Greedy Best-First Search
- **Interactive Grid**: Click to set start point, end point, and draw walls
- **Real-time Visualization**: See the algorithm's exploration process and the final path
- **Diagonal Movement**: Toggle diagonal movement support
- **Performance Metrics**: View computation time for each algorithm
- **Responsive Design**: Works seamlessly on different screen sizes

## Technology Stack

### Frontend
- **React 19** - UI library
- **Vite** - Build tool with HMR
- **JavaScript/JSX** - Application logic and components
- **CSS** - Styling

### Backend
- **C++** - High-performance pathfinding algorithms
- **HTTP/REST API** - Communication interface
- **CORS Enabled** - Cross-origin requests support

## Project Structure

```
PATHFINDING/
├── backend/                          # C++ REST API server
│   ├── src/
│   │   ├── main.cpp                 # HTTP server implementation
│   │   ├── pathfinding.cpp          # Algorithm implementations
│   │   ├── pathfinding.h            # Algorithm declarations
│   │   ├── node.h                   # Node data structure
│   │   ├── API.md                   # API documentation
│   │   ├── Makefile                 # Build configuration
│   │   └── build.bat                # Windows build script
│   └── .gitignore
│
├── path-finder/                      # React frontend application
│   ├── src/
│   │   ├── components/
│   │   │   ├── Node/               # Grid cell component
│   │   │   └── PathfindingVisualizer/  # Main visualizer
│   │   ├── App.jsx                 # Root component
│   │   ├── main.jsx                # Entry point
│   │   └── index.css               # Global styles
│   ├── public/                     # Static assets
│   ├── package.json                # Dependencies
│   ├── vite.config.js              # Vite configuration
│   └── .gitignore
│
├── README.md                         # This file
├── QUICKSTART.md                     # Quick start guide
└── SETUP.md                          # Detailed setup instructions
```

## Quick Start

### Prerequisites

- **Node.js** 16+ (for frontend)
- **npm** 8+ (for frontend)
- **C++ Compiler** (g++, clang, or MSVC for backend)
- **CMake** or **Make** (for building C++ backend)

### Installation & Running

1. **Clone the repository**
   ```bash
   git clone https://github.com/yourusername/pathfinding-visualizer.git
   cd pathfinding-visualizer
   ```

2. **Setup and run the backend**
   ```bash
   cd backend/src
   
   # On Windows
   ./build.bat
   
   # On Linux/Mac
   make
   
   # Run the server
   ./pathfinding  # Linux/Mac
   # or
   pathfinding.exe  # Windows
   ```

3. **Setup and run the frontend** (in a new terminal)
   ```bash
   cd path-finder
   npm install
   npm run dev
   ```

4. **Open in browser**
   Navigate to `http://localhost:5173` (or the URL shown in your terminal)

For more detailed instructions, see [QUICKSTART.md](QUICKSTART.md) and [SETUP.md](SETUP.md).

## Usage

1. **Draw the grid:**
   - Click on cells to create walls
   - Use different tools to place start (green) and end (red) points

2. **Select an algorithm:**
   - Choose from A*, Dijkstra, BFS, DFS, or Greedy

3. **Configure options:**
   - Toggle diagonal movement if desired
   - Adjust grid size

4. **Run the visualization:**
   - Click "Find Path" button
   - Watch as the algorithm explores cells (blue = visited)
   - The final path is highlighted in yellow

5. **Analyze results:**
   - Review computation time
   - Compare different algorithms

## API Documentation

The backend exposes a REST API for pathfinding computation. Full API documentation is available in [backend/src/API.md](backend/src/API.md).

### Example Request

```bash
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "A_STAR",
    "grid": [[0,0,1],[0,1,0],[0,0,0]],
    "start": [0,0],
    "end": [2,2],
    "allowDiagonal": true
  }'
```

## Supported Algorithms

| Algorithm | Optimal | Complete | Time Complexity | Space Complexity |
|-----------|---------|----------|-----------------|------------------|
| A* | ✓ | ✓ | O(b^d) | O(b^d) |
| Dijkstra | ✓ | ✓ | O((V+E)logV) | O(V) |
| BFS | ✓ | ✓ | O(V+E) | O(V) |
| DFS | ✗ | ✗ | O(V+E) | O(V) |
| Greedy | ✗ | ✗ | O(b^d) | O(b^d) |

*Note: Optimality and completeness depend on the specific implementation and heuristic used.*

## Development

### Frontend Development
```bash
cd path-finder
npm run dev      # Start dev server with HMR
npm run build    # Build for production
npm run lint     # Run ESLint
npm run preview  # Preview production build
```

### Backend Development
See [SETUP.md](SETUP.md) for detailed backend development instructions.

## Contributing

Contributions are welcome! Please see [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines on how to contribute.

## Performance Notes

- Backend is implemented in C++ for optimal performance
- Algorithms are computationally efficient even for large grids
- Frontend uses React for responsive UI updates
- API communication is optimized for minimal latency

## Troubleshooting

### Backend won't compile
- Ensure you have a C++ compiler installed (g++, clang, MSVC)
- On Windows, use Visual Studio or MinGW
- On Linux/Mac, install via: `sudo apt-get install build-essential` (Linux) or Xcode (Mac)

### Frontend won't start
- Ensure Node.js is installed: `node --version`
- Clear `node_modules` and reinstall: `rm -rf node_modules && npm install`
- Try a different port: `npm run dev -- --port 5174`

### Connection refused to backend
- Verify backend is running on port 8080
- Check firewall settings
- On Windows, allow C++ application through firewall

### No path found
- Ensure start and end points are placed on non-wall cells
- Check if the destination is reachable (not surrounded by walls)
- Try enabling diagonal movement

## License

[Specify your license here - e.g., MIT, GPL, etc.]

## Author

[Your name/username]

## Acknowledgments

- Inspired by educational pathfinding visualizers
- Algorithms based on standard implementations
