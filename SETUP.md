# Backend Setup & Development Guide

Complete guide for building and running the C++ pathfinding backend.

## Overview

The backend is a high-performance REST API server built in C++ that implements various pathfinding algorithms. It handles algorithm computation and returns results as JSON to the frontend.

## Technology Stack

- **C++** - Standard algorithms and performance
- **HTTP/REST** - API communication protocol
- **JSON** - Request/response format
- **CORS** - Cross-origin request support

## Prerequisites

### Windows
- **Visual Studio Build Tools 2022** or **MinGW-w64**
- Or **Visual Studio Community** with C++ workload installed
- **Make** (included with MinGW or install via Chocolatey: `choco install make`)

### Linux
```bash
sudo apt-get update
sudo apt-get install build-essential
sudo apt-get install g++
```

### macOS
```bash
xcode-select --install
```

## Project Structure

```
backend/src/
├── main.cpp              # HTTP server, request handling, logging
├── pathfinding.cpp       # Algorithm implementations
├── pathfinding.h         # Algorithm declarations and types
├── node.h                # Node data structure for graph algorithms
├── API.md                # Complete API documentation
├── Makefile              # Build configuration (Linux/Mac)
└── build.bat             # Build script (Windows)
```

## Building

### Option 1: Windows (Using build.bat)

```bash
cd backend\src
build.bat
```

This will compile and create `pathfinding.exe`.

### Option 2: Windows (Using Visual Studio)

1. Open **Developer Command Prompt for VS**
2. Navigate to `backend/src`
3. Run: `cl main.cpp pathfinding.cpp /o pathfinding.exe`

### Option 3: Linux/Mac (Using Makefile)

```bash
cd backend/src
make
```

This will compile and create the `pathfinding` executable.

### Option 4: Manual Compilation

```bash
cd backend/src

# Linux/Mac
g++ -std=c++17 -O2 -o pathfinding main.cpp pathfinding.cpp

# Windows (MinGW)
g++ -std=c++17 -O2 -o pathfinding.exe main.cpp pathfinding.cpp
```

## Running the Server

### Windows
```bash
.\pathfinding.exe
```

### Linux/Mac
```bash
./pathfinding
```

### Expected Output
```
[2024-02-03 14:23:45.123] Starting server on port 8080...
[2024-02-03 14:23:45.456] OPTIONS /pathfinding 200
[2024-02-03 14:23:46.789] POST /pathfinding 200 | algo=A_STAR grid=20x50 time=5ms
```

## API Endpoints

### Main Endpoint

**POST** `/pathfinding` - Compute pathfinding

For full API documentation, see [API.md](API.md).

### Quick Example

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

## Configuration

### Port

To change the port from 8080, edit `main.cpp`:

```cpp
const int PORT = 8080;  // Change this value
```

Then recompile.

### Grid Size Limits

Default limits in `main.cpp`:

```cpp
const int MAX_GRID_ROWS = 1000;
const int MAX_GRID_COLS = 1000;
```

## Algorithms

The backend implements these pathfinding algorithms:

| Algorithm | Type | Optimal | Complete |
|-----------|------|---------|----------|
| **A*** | Informed | ✓ | ✓ |
| **Dijkstra** | Uninformed | ✓ | ✓ |
| **BFS** | Uninformed | ✓ (unweighted) | ✓ |
| **DFS** | Uninformed | ✗ | ✗ |
| **Greedy** | Informed | ✗ | ✗ |

### Algorithm Details

- **A\***: Uses Manhattan distance heuristic, optimal path finding
- **Dijkstra**: Explores all distances uniformly, guaranteed shortest path
- **BFS**: Explores level by level, optimal for unweighted grids
- **DFS**: Explores depth-first, no optimality guarantee
- **Greedy**: Uses only heuristic, fast but not optimal

## Development

### Code Structure

**main.cpp**
- HTTP server implementation
- Request parsing and validation
- Response formatting
- Logging functionality
- CORS headers

**pathfinding.cpp & pathfinding.h**
- Algorithm implementations
- Graph/grid traversal logic
- Result computation

**node.h**
- Node structure for graph algorithms
- Comparison operators for priority queues

### Adding a New Algorithm

1. Add function declaration to `pathfinding.h`:
   ```cpp
   PathfindingResult myNewAlgorithm(const Grid& grid, Point start, Point end, bool diagonal);
   ```

2. Implement in `pathfinding.cpp`:
   ```cpp
   PathfindingResult myNewAlgorithm(const Grid& grid, Point start, Point end, bool diagonal) {
       // Implementation
       return {visited, path};
   }
   ```

3. Add case to switch statement in `main.cpp`:
   ```cpp
   case Algorithm::MY_NEW_ALGO:
       result = myNewAlgorithm(grid, start, end, allowDiagonal);
       break;
   ```

### Performance Optimization Tips

- Use references for large data structures
- Pre-allocate vectors with `.reserve()`
- Use move semantics for returning large objects
- Compile with optimization flags (`-O2` or `-O3`)

## Troubleshooting

### Build Errors

**"g++ command not found"**
- Linux: `sudo apt-get install build-essential`
- Mac: `xcode-select --install`
- Windows: Install MinGW or Visual Studio Build Tools

**"cannot open file pathfinding.cpp"**
- Ensure you're in the `backend/src` directory
- Check file permissions

### Runtime Errors

**"Port 8080 already in use"**
- Change port in `main.cpp` and recompile
- Or kill the process using port 8080:
  - Windows: `netstat -ano | findstr :8080`
  - Linux/Mac: `lsof -i :8080`

**"Invalid request JSON"**
- Verify JSON format in your request
- Check all required fields are present
- Ensure array format: `[[row, col], ...]`

**"Algorithm not found"**
- Verify algorithm name matches exactly: `A_STAR`, `DIJKSTRA`, `BFS`, `DFS`, `GREEDY`
- Check capitalization

### Performance Issues

**Slow computation on large grids:**
- Reduce grid size
- Check if CORS requests are being processed efficiently
- Compile with optimization flags: `g++ -O3 ...`

**Memory usage high:**
- Implement result caching if processing same grid repeatedly
- Optimize visited cells storage

## Testing

### Manual Testing

```bash
# Start server
./pathfinding

# In another terminal, test with curl
curl -X POST http://localhost:8080/pathfinding \
  -H "Content-Type: application/json" \
  -d '{"algorithm":"A_STAR","grid":[[0,0],[0,0]],"start":[0,0],"end":[1,1],"allowDiagonal":true}'
```

### Automated Testing

Consider testing with:
- Postman (UI-based API testing)
- Python requests library
- Node.js fetch API

## Deployment

### Windows Server
1. Compile with Visual Studio Build Tools
2. Create batch file to start server on boot
3. Use Task Scheduler or Windows Service wrapper

### Linux Server
1. Compile with g++
2. Use systemd service file
3. Run with `systemd` or `supervisor`

Example systemd service (`/etc/systemd/system/pathfinding.service`):
```ini
[Unit]
Description=PathFinding API Backend
After=network.target

[Service]
Type=simple
User=www-data
WorkingDirectory=/opt/pathfinding
ExecStart=/opt/pathfinding/pathfinding
Restart=always

[Install]
WantedBy=multi-user.target
```

## Performance Benchmarks

Typical computation times on modern hardware:

- **20x50 grid**: ~1-5ms
- **50x50 grid**: ~5-20ms
- **100x100 grid**: ~50-200ms

Varies by algorithm and complexity.

## Contributing

When modifying the backend:
- Follow existing code style
- Add comments for complex logic
- Test with various grid sizes
- Update API documentation if endpoints change
- Ensure CORS headers are maintained

## License

[Specify license]
