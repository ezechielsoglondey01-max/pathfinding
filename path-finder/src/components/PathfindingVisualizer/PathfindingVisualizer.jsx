import React, { useState, useEffect, useCallback } from 'react';
import './PathfindingVisualizer.css';
import Node from '../Node/Node.jsx';

const DEFAULT_ROWS = 20;
const DEFAULT_COLS = 50;
const MIN_ROWS = 5;
const MAX_ROWS = 40;
const MIN_COLS = 10;
const MAX_COLS = 80;

const PathfindingVisualizer = () => {
  const [rows, setRows] = useState(DEFAULT_ROWS);
  const [cols, setCols] = useState(DEFAULT_COLS);
  const [grid, setGrid] = useState([]);
  const [isRunning, setIsRunning] = useState(false);
  const [startNode, setStartNode] = useState({ row: 10, col: 5 });
  const [endNode, setEndNode] = useState({ row: 10, col: 45 });
  const [mouseAction, setMouseAction] = useState(null); 
  const [stats, setStats] = useState({ time: 0, length: 0 });
  const [algorithm, setAlgorithm] = useState('A_STAR');
  const [allowDiagonal, setAllowDiagonal] = useState(true);
  const [wallPattern, setWallPattern] = useState('none');

  // Predefined wall patterns
  const wallPatterns = {
    none: () => [],
    maze: () => {
      const walls = [];
      // Vertical walls with gaps
      for (let c = 8; c < cols - 5; c += 8) {
        const gapRow = Math.floor(Math.random() * (rows - 4)) + 2;
        for (let r = 0; r < rows; r++) {
          if (Math.abs(r - gapRow) > 1) walls.push([r, c]);
        }
      }
      // Horizontal walls with gaps
      for (let r = 5; r < rows - 2; r += 5) {
        const gapCol = Math.floor(Math.random() * (cols - 10)) + 5;
        for (let c = 0; c < cols; c++) {
          if (Math.abs(c - gapCol) > 2 && !walls.some(([wr, wc]) => wr === r && wc === c)) {
            walls.push([r, c]);
          }
        }
      }
      return walls;
    },
    spiral: () => {
      const walls = [];
      let top = 2, bottom = rows - 3, left = 8, right = cols - 8;
      let direction = 0;
      while (top < bottom && left < right) {
        if (direction === 0) {
          for (let c = left; c <= right - 3; c++) walls.push([top, c]);
          top += 3;
        } else if (direction === 1) {
          for (let r = top; r <= bottom - 3; r++) walls.push([r, right]);
          right -= 4;
        } else if (direction === 2) {
          for (let c = right; c >= left + 3; c--) walls.push([bottom, c]);
          bottom -= 3;
        } else {
          for (let r = bottom; r >= top + 3; r--) walls.push([r, left]);
          left += 4;
        }
        direction = (direction + 1) % 4;
      }
      return walls;
    },
    random: () => {
      const walls = [];
      for (let r = 0; r < rows; r++) {
        for (let c = 0; c < cols; c++) {
          if (Math.random() < 0.25) walls.push([r, c]);
        }
      }
      return walls;
    },
    diagonal: () => {
      const walls = [];
      // Diagonal barriers
      for (let i = 0; i < Math.min(rows, cols); i++) {
        if (i < rows && i + 10 < cols) walls.push([i, i + 10]);
        if (i < rows && cols - i - 15 >= 0) walls.push([i, cols - i - 15]);
      }
      // Add thickness
      for (let i = 0; i < Math.min(rows, cols); i++) {
        if (i < rows && i + 11 < cols) walls.push([i, i + 11]);
        if (i < rows && cols - i - 14 >= 0) walls.push([i, cols - i - 14]);
      }
      return walls;
    },
    channels: () => {
      const walls = [];
      for (let r = 3; r < rows - 3; r += 4) {
        for (let c = 0; c < cols; c++) {
          if (c < 10 || c > cols - 10) continue;
          if (r % 8 === 3 && c > 15) walls.push([r, c]);
          if (r % 8 === 7 && c < cols - 15) walls.push([r, c]);
        }
      }
      return walls;
    }
  };

  const applyWallPattern = (patternName) => {
    if (isRunning) return;
    setWallPattern(patternName);
    
    const pattern = wallPatterns[patternName];
    if (!pattern) return;
    
    const walls = pattern();
    
    setGrid(prev => {
      return prev.map((row, rIdx) => 
        row.map((node, cIdx) => {
          // Don't place walls on start or end
          if (node.isStart || node.isEnd) return { ...node, isWall: false };
          const isWall = walls.some(([wr, wc]) => wr === rIdx && wc === cIdx);
          return { ...node, isWall, isVisited: false, isPath: false };
        })
      );
    });
  };

  // Initialisation inspirée de View.init
  useEffect(() => {
    const initialGrid = [];
    const defaultStartRow = Math.min(Math.floor(rows / 2), rows - 1);
    const defaultStartCol = Math.min(5, cols - 1);
    const defaultEndRow = Math.min(Math.floor(rows / 2), rows - 1);
    const defaultEndCol = Math.min(cols - 5, cols - 1);
    
    for (let r = 0; r < rows; r++) {
      const row = [];
      for (let c = 0; c < cols; c++) {
        row.push({
          row: r, col: c,
          isStart: r === defaultStartRow && c === defaultStartCol,
          isEnd: r === defaultEndRow && c === defaultEndCol,
          isWall: false, isVisited: false, isPath: false
        });
      }
      initialGrid.push(row);
    }
    setGrid(initialGrid);
    setStartNode({ row: defaultStartRow, col: defaultStartCol });
    setEndNode({ row: defaultEndRow, col: defaultEndCol });
  }, [rows, cols]);

  // Gestion intelligente des clics (View.setAttributeAt)
  const handleMouseDown = (row, col) => {
    if (isRunning) return;
    const node = grid[row][col];
    
    if (node.isStart) setMouseAction('move-start');
    else if (node.isEnd) setMouseAction('move-end');
    else {
      setMouseAction(node.isWall ? 'erase' : 'draw');
      toggleWall(row, col, !node.isWall);
    }
  };

  const handleMouseEnter = (row, col) => {
    if (!mouseAction || isRunning) return;
    
    if (mouseAction === 'move-start') {
      updateStartEnd(row, col, 'start');
    } else if (mouseAction === 'move-end') {
      updateStartEnd(row, col, 'end');
    } else {
      toggleWall(row, col, mouseAction === 'draw');
    }
  };

  const toggleWall = (row, col, isWall) => {
    setGrid(prev => {
      const newGrid = [...prev];
      if (newGrid[row][col].isStart || newGrid[row][col].isEnd) return prev;
      newGrid[row] = [...newGrid[row]];
      newGrid[row][col] = { ...newGrid[row][col], isWall };
      return newGrid;
    });
  };

  const updateStartEnd = (row, col, type) => {
    setGrid(prev => {
      const newGrid = prev.map(r => r.map(n => ({
        ...n, 
        isStart: type === 'start' ? (n.row === row && n.col === col) : n.isStart,
        isEnd: type === 'end' ? (n.row === row && n.col === col) : n.isEnd
      })));
      if (type === 'start') setStartNode({row, col});
      else setEndNode({row, col});
      return newGrid;
    });
  };

  // Animation optimisée (Inspirée de View.colorizeNode)
  const animateResults = async (visited, path, computationTime = 0) => {
    for (let i = 0; i < visited.length; i++) {
      const [r, c] = visited[i];
      setTimeout(() => {
        setGrid(prev => {
          const newGrid = [...prev];
          newGrid[r] = [...newGrid[r]];
          newGrid[r][c] = { ...newGrid[r][c], isVisited: true };
          return newGrid;
        });
      }, i * 10);
    }

    setTimeout(() => {
      path.forEach(([r, c], i) => {
        setTimeout(() => {
          setGrid(prev => {
            const newGrid = [...prev];
            newGrid[r] = [...newGrid[r]];
            newGrid[r][c] = { ...newGrid[r][c], isPath: true, isVisited: false };
            return newGrid;
          });
        }, i * 30);
      });
      
      setStats({
        time: computationTime,
        length: path.length
      });
      setIsRunning(false);
    }, visited.length * 10);
  };

  const clearPath = () => {
    if (isRunning) return;
    setGrid(prev => 
      prev.map(row => 
        row.map(node => ({
          ...node,
          isVisited: false,
          isPath: false,
        }))
      )
    );
  };

  const resetGrid = () => {
    if (isRunning) return;
    const initialGrid = [];
    const defaultStartRow = Math.min(Math.floor(rows / 2), rows - 1);
    const defaultStartCol = Math.min(5, cols - 1);
    const defaultEndRow = Math.min(Math.floor(rows / 2), rows - 1);
    const defaultEndCol = Math.min(cols - 5, cols - 1);
    
    for (let r = 0; r < rows; r++) {
      const row = [];
      for (let c = 0; c < cols; c++) {
        row.push({
          row: r, col: c,
          isStart: r === defaultStartRow && c === defaultStartCol,
          isEnd: r === defaultEndRow && c === defaultEndCol,
          isWall: false, isVisited: false, isPath: false
        });
      }
      initialGrid.push(row);
    }
    setGrid(initialGrid);
    setStartNode({ row: defaultStartRow, col: defaultStartCol });
    setEndNode({ row: defaultEndRow, col: defaultEndCol });
  };

  const visualizePathfinding = async () => {
    if (isRunning) return;
    
    setIsRunning(true);
    clearPath();

    const gridData = grid.map(rowArray =>
      rowArray.map(node => (node.isWall ? 1 : 0))
    );

    const requestBody = {
      algorithm: algorithm,
      grid: gridData,
      start: [startNode.row, startNode.col],
      end: [endNode.row, endNode.col],
      allowDiagonal: allowDiagonal,
    };

    try {
      const response = await fetch('http://localhost:8080/pathfinding', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify(requestBody),
      });

      if (!response.ok) {
        throw new Error('Pathfinding failed');
      }

      const data = await response.json();
      
      if (data.visited && data.path) {
        animateResults(data.visited, data.path, data.computationTime || 0);
      } else {
        setIsRunning(false);
      }
    } catch (error) {
      console.error('Error:', error);
      alert('Failed to find path. Backend might be offline.');
      setIsRunning(false);
    }
  };

  const testWithMockData = async () => {
    if (isRunning) return;
    
    setIsRunning(true);
    clearPath();

    const mockVisited = [];
    const mockPath = [];
    
    const startR = startNode.row;
    const startC = startNode.col;
    const endR = endNode.row;
    const endC = endNode.col;
    
    // Simulate BFS-like exploration
    for (let radius = 1; radius <= Math.max(rows, cols); radius++) {
      for (let dr = -radius; dr <= radius; dr++) {
        for (let dc = -radius; dc <= radius; dc++) {
          if (Math.abs(dr) === radius || Math.abs(dc) === radius) {
            const r = startR + dr;
            const c = startC + dc;
            if (r >= 0 && r < rows && c >= 0 && c < cols) {
              if (!grid[r][c].isWall && !grid[r][c].isStart && !grid[r][c].isEnd) {
                mockVisited.push([r, c]);
              }
            }
          }
        }
      }
      if (Math.abs(endR - startR) <= radius && Math.abs(endC - startC) <= radius) {
        break;
      }
    }

    // Generate path from start to end
    let currentR = startR;
    let currentC = startC;
    
    while (currentR !== endR || currentC !== endC) {
      if (currentC < endC) currentC++;
      else if (currentC > endC) currentC--;
      else if (currentR < endR) currentR++;
      else if (currentR > endR) currentR--;
      
      if (currentR !== endR || currentC !== endC) {
        mockPath.push([currentR, currentC]);
      }
    }

    animateResults(mockVisited, mockPath);
  };

  return (
    <div className="visualizer-container" onMouseUp={() => setMouseAction(null)}>
      {/* Titre en haut */}
      <h1 className="main-title">Pathfinder</h1>

      {/* Légende des couleurs avec sélecteur de pattern */}
      <div className="legend-container">
        <div className="grid-size-selector">
          <label>
            Rows:
            <input
              type="number"
              value={rows}
              onChange={(e) => setRows(Math.max(MIN_ROWS, Math.min(MAX_ROWS, parseInt(e.target.value) || MIN_ROWS)))}
              min={MIN_ROWS}
              max={MAX_ROWS}
              disabled={isRunning}
              className="size-input"
            />
          </label>
          <label>
            Cols:
            <input
              type="number"
              value={cols}
              onChange={(e) => setCols(Math.max(MIN_COLS, Math.min(MAX_COLS, parseInt(e.target.value) || MIN_COLS)))}
              min={MIN_COLS}
              max={MAX_COLS}
              disabled={isRunning}
              className="size-input"
            />
          </label>
        </div>
        
        <select 
          className="pattern-select"
          value={wallPattern}
          onChange={(e) => applyWallPattern(e.target.value)}
          disabled={isRunning}
        >
          <option value="none">No Pattern</option>
          <option value="maze">Maze</option>
          <option value="spiral">Spiral</option>
          <option value="random">Random (25%)</option>
          <option value="diagonal">Diagonal Barriers</option>
          <option value="channels">Channels</option>
        </select>
        
        <div className="legend">
          <div className="legend-item"><span className="node-icon node-start-icon"></span>Start</div>
          <div className="legend-item"><span className="node-icon node-target-icon"></span>Target</div>
          <div className="legend-item"><span className="node-icon node-wall-icon"></span>Wall</div>
          <div className="legend-item"><span className="node-icon node-visited-icon"></span>Visited</div>
          <div className="legend-item"><span className="node-icon node-path-icon"></span>Path</div>
        </div>
      </div>

      {/* Contenu principal: Grid à gauche, Panel à droite */}
      <div className="main-content">
        {/* Grille */}
        <div className="grid-wrapper" onMouseLeave={() => setMouseAction(null)}>
          <div className="grid">
            {grid.map((row, rIdx) => (
              <div key={rIdx} className="row">
                {row.map((node, cIdx) => (
                  <div
                    key={`${rIdx}-${cIdx}`}
                    onMouseDown={() => handleMouseDown(rIdx, cIdx)}
                    onMouseEnter={() => handleMouseEnter(rIdx, cIdx)}
                    className={`node ${node.isStart ? 'node-start' : ''} ${node.isEnd ? 'node-end' : ''} ${node.isWall ? 'node-wall' : ''} ${node.isVisited ? 'node-visited' : ''} ${node.isPath ? 'node-path' : ''}`}
                  />
                ))}
              </div>
            ))}
          </div>
        </div>

        {/* Panel de contrôle vertical à droite */}
        <div className="controls-panel">
          <div className="status-indicator">
            <span className={`status-dot ${isRunning ? 'running' : 'ready'}`}></span>
            {isRunning ? 'Visualizing...' : 'Ready'}
          </div>

          <div className="control-section">
            <h3>Algorithm</h3>
            <select
              value={algorithm}
              onChange={(e) => setAlgorithm(e.target.value)}
              disabled={isRunning}
              className="algorithm-select"
            >
              <option value="A_STAR">A* Search</option>
              <option value="DIJKSTRA">Dijkstra's Algorithm</option>
              <option value="BFS">Breadth-First Search</option>
              <option value="DFS">Depth-First Search</option>
              <option value="GREEDY">Greedy Best-First</option>
            </select>
          </div>

          <div className="control-section">
            <h3>Options</h3>
            <label className="checkbox-label">
              <input
                type="checkbox"
                checked={allowDiagonal}
                onChange={(e) => setAllowDiagonal(e.target.checked)}
                disabled={isRunning}
              />
              Allow Diagonal
            </label>
          </div>

          <div className="control-section actions">
            <h3>Actions</h3>
            <button onClick={visualizePathfinding} disabled={isRunning} className="btn btn-primary">
              ▶ Visualize
            </button>
            <button onClick={testWithMockData} disabled={isRunning} className="btn btn-test">
              🧪 Test Mock
            </button>
            <button onClick={clearPath} disabled={isRunning} className="btn btn-outline">
              Clear Path
            </button>
            <button onClick={resetGrid} disabled={isRunning} className="btn btn-outline">
              Reset Board
            </button>
          </div>

          <div className="stats-panel">
            <h3>Statistics</h3>
            <p>⏱ Time: {stats.time}ms</p>
            <p>📏 Path Length: {stats.length} units</p>
          </div>
        </div>
      </div>
    </div>
  );
};

export default PathfindingVisualizer;
