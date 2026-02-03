# PathFinding Backend

High-performance C++ REST API server for pathfinding algorithms.

## Quick Overview

- **Language**: C++
- **Port**: 8080
- **Interface**: REST API (HTTP/JSON)
- **Algorithms**: A*, Dijkstra, BFS, DFS, Greedy

## Files

- **main.cpp** - HTTP server and request handling
- **pathfinding.cpp** - Algorithm implementations
- **pathfinding.h** - Type definitions
- **node.h** - Node data structure
- **API.md** - Complete API documentation
- **Makefile** - Build script for Linux/Mac
- **build.bat** - Build script for Windows

## Build

### Linux/Mac
```bash
make
./pathfinding
```

### Windows
```bash
build.bat
pathfinding.exe
```

## API

See [API.md](API.md) for complete API documentation.

### Example Request
```bash
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{
    "algorithm": "A_STAR",
    "grid": [[0,0],[0,0]],
    "start": [0,0],
    "end": [1,1],
    "allowDiagonal": true
  }'
```

## Configuration

See [SETUP.md](../SETUP.md) for detailed configuration and development guide.

## Performance

- Optimized C++ implementation
- Typical computation: 1-200ms depending on grid size
- Supports grids up to 1000x1000

For more information, see the main [README.md](../README.md) and [SETUP.md](../SETUP.md).
