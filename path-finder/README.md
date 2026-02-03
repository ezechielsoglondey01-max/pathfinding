# PathFinding Visualizer - Frontend

React-based interactive visualizer for pathfinding algorithms.

## Overview

This is the frontend application for the PathFinding Visualizer. It provides an interactive grid-based interface for visualizing different pathfinding algorithms in action.

## Technology Stack

- **React 19** - Modern UI library with hooks
- **Vite** - Ultra-fast build tool
- **JavaScript/JSX** - Application code
- **CSS** - Component styling
- **ESLint** - Code quality

## Project Structure

```
src/
├── components/
│   ├── Node/
│   │   ├── Node.jsx          # Individual grid cell component
│   │   └── Node.css          # Cell styling
│   └── PathfindingVisualizer/
│       ├── PathfindingVisualizer.jsx    # Main visualizer component
│       └── PathfindingVisualizer.css    # Visualizer styling
├── App.jsx                   # Root application component
├── App.css                   # Application-level styles
├── main.jsx                  # React entry point
└── index.css                 # Global styles
```

## Features

- **Interactive Grid**: Click to place walls, start point, and end point
- **Algorithm Selection**: Choose from 5 different pathfinding algorithms
- **Real-time Visualization**: Watch the algorithm explore the grid
- **Diagonal Movement**: Toggle support for diagonal pathfinding
- **Performance Metrics**: View computation time for each run
- **Responsive Design**: Works on desktop and tablet devices
- **Grid Customization**: Adjust grid dimensions as needed

## Installation

```bash
npm install
```

## Development

Start the development server with HMR (Hot Module Replacement):

```bash
npm run dev
```

The application will be available at `http://localhost:5173/`

## Building

Create an optimized production build:

```bash
npm run build
```

The build output will be in the `dist/` directory.

## Preview

Preview the production build locally:

```bash
npm run preview
```

## Linting

Check code quality:

```bash
npm lint
```

## Dependencies

### Production
- **react** - UI library
- **react-dom** - React DOM rendering

### Development
- **@vitejs/plugin-react** - React plugin for Vite
- **eslint** - Code linter
- **eslint-plugin-react-hooks** - React hooks linting rules
- **eslint-plugin-react-refresh** - React refresh support
- **vite** - Build tool

## Environment Variables

Currently, no environment variables are required. The frontend will connect to the backend at `http://localhost:8080` by default.

To customize the backend URL, modify the API endpoint in `PathfindingVisualizer.jsx`.

## Component Details

### Node Component
Represents a single cell in the grid. Handles:
- Visual states (wall, start, end, visited, path)
- Click interactions
- Styling based on state

### PathfindingVisualizer Component
Main component that manages:
- Grid state and rendering
- Algorithm selection and execution
- Animation and visualization
- Backend API communication

## How It Works

1. **Setup**: User creates a grid with walls, start point, and end point
2. **Request**: Frontend sends grid and algorithm selection to backend API
3. **Computation**: C++ backend computes the path using selected algorithm
4. **Response**: Backend returns visited cells and optimal path
5. **Visualization**: Frontend animates visited cells, then displays final path

## Customization

### Grid Size
Modify default grid dimensions in `PathfindingVisualizer.jsx`:
```javascript
const DEFAULT_ROWS = 20;
const DEFAULT_COLS = 50;
```

### Colors
Update colors in `PathfindingVisualizer.css`:
```css
.wall { ... }
.start { ... }
.end { ... }
.visited { ... }
.path { ... }
```

## Browser Support

- Chrome 90+
- Firefox 88+
- Safari 14+
- Edge 90+

## Performance

- Grid updates are optimized using React's virtual DOM
- Animations use CSS for smooth performance
- API calls are debounced to prevent excessive requests

## Troubleshooting

### Backend connection issues
- Ensure backend is running on `http://localhost:8080`
- Check browser console for network errors (F12 > Network tab)
- Verify CORS is enabled in backend

### Slow performance
- Reduce grid size for faster computation
- Check browser performance (Chrome DevTools > Performance tab)
- Close other applications to free up resources

### Build errors
- Delete `node_modules/` and `package-lock.json`
- Run `npm install` again
- Clear browser cache

## Contributing

For contribution guidelines, see [CONTRIBUTING.md](../CONTRIBUTING.md)
