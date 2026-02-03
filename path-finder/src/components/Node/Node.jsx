import React from 'react';
import './Node.css';

const Node = ({ 
  row, 
  col, 
  isStart, 
  isEnd, 
  isWall, 
  isVisited, 
  isPath,
  onMouseDown,
  onMouseEnter,
  onMouseUp
}) => {
  const extraClassName = 
    isEnd ? 'node-end' :
    isStart ? 'node-start' :
    isPath ? 'node-path' :
    isVisited ? 'node-visited' :
    isWall ? 'node-wall' : '';

  return (
    <div
      id={`node-${row}-${col}`}
      className={`node ${extraClassName}`}
      onMouseDown={() => onMouseDown(row, col)}
      onMouseEnter={() => onMouseEnter(row, col)}
      onMouseUp={() => onMouseUp()}
    ></div>
  );
};

export default Node;
