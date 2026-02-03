# Changelog

All notable changes to the PathFinding Visualizer project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2024-02-03

### Added
- Initial release of PathFinding Visualizer
- Interactive grid-based visualization interface
- Multiple pathfinding algorithms:
  - A* Search algorithm
  - Dijkstra's algorithm
  - Breadth-First Search (BFS)
  - Depth-First Search (DFS)
  - Greedy Best-First Search
- Real-time algorithm visualization with animation
- Diagonal movement toggle
- Performance metrics display (computation time)
- React-based frontend with Vite
- C++ REST API backend
- Cross-origin request (CORS) support
- Complete API documentation
- Setup and quickstart guides
- Contribution guidelines

### Features
- **Frontend (React + Vite)**
  - Interactive node-based grid component
  - Algorithm selection dropdown
  - Grid customization (size adjustment)
  - Start and end point placement
  - Wall drawing functionality
  - Animation of visited cells and final path
  - Responsive design

- **Backend (C++)**
  - HTTP REST API on port 8080
  - Multiple pathfinding algorithm implementations
  - JSON request/response format
  - Logging of all requests with performance metrics
  - Support for grids up to 1000x1000
  - Optional diagonal movement support

### Documentation
- README.md - Project overview and features
- QUICKSTART.md - Quick start guide
- SETUP.md - Detailed backend setup instructions
- path-finder/README.md - Frontend documentation
- backend/src/API.md - Complete API specification
- CONTRIBUTING.md - Contribution guidelines
- CODE_OF_CONDUCT.md - Community code of conduct
- LICENSE - MIT license

---

## Upcoming Features (Planned)

### Version 1.1.0
- [ ] Algorithm comparison tool (side-by-side performance)
- [ ] Custom heuristic options for A*
- [ ] Weighted grid support
- [ ] Export visualization as image
- [ ] Keyboard shortcuts
- [ ] Dark mode theme

### Version 1.2.0
- [ ] Bidirectional search implementation
- [ ] Jump Point Search (JPS) algorithm
- [ ] Theta* algorithm
- [ ] Multiple start/end points
- [ ] Preset maze patterns

### Version 2.0.0
- [ ] 3D pathfinding visualization
- [ ] Network pathfinding support
- [ ] Algorithm performance analytics dashboard
- [ ] REST API rate limiting
- [ ] WebSocket support for real-time updates
- [ ] User account and saved grids

---

## Guidelines for Changelog Entries

When contributing, please update this changelog with your changes:

- Use present tense ("Add feature" not "Added feature")
- Use the imperative mood ("Move cursor to..." not "Moves cursor to...")
- Reference issues and pull requests liberally after the description
- Keep entries organized by type (Added, Changed, Deprecated, Removed, Fixed, Security)

Example format:
```
### [Unreleased]

#### Added
- New algorithm X implementation
- Grid export functionality

#### Fixed
- Bug in diagonal pathfinding calculation (#123)

#### Changed
- Improved API response time
```
