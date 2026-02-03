# Contributing to PathFinding Visualizer

Thank you for your interest in contributing! We welcome contributions from everyone.

## Ways to Contribute

- **Report bugs** - Open an issue with detailed information
- **Suggest features** - Propose improvements or new algorithms
- **Fix bugs** - Submit pull requests for existing issues
- **Add algorithms** - Implement new pathfinding algorithms
- **Improve documentation** - Clarify or expand existing docs
- **Optimize performance** - Improve code efficiency

## Getting Started

### 1. Fork the Repository

Click the "Fork" button on GitHub to create your copy.

### 2. Clone Your Fork

```bash
git clone https://github.com/YOUR_USERNAME/pathfinding-visualizer.git
cd pathfinding-visualizer
```

### 3. Create a Branch

Use a descriptive branch name:

```bash
git checkout -b feature/add-bidirectional-search
# or
git checkout -b bugfix/fix-diagonal-movement
```

## Development Workflow

### Frontend Development

```bash
cd path-finder
npm install
npm run dev
```

Follow these guidelines:
- Use functional components with hooks
- Keep components focused and reusable
- Write meaningful component names
- Add comments for complex logic
- Test in multiple browsers

### Backend Development

```bash
cd backend/src
make  # or build.bat on Windows
./pathfinding
```

Follow these guidelines:
- Follow C++ best practices
- Use meaningful variable names
- Add comments for algorithms
- Keep functions focused
- Test with various grid sizes

### Testing

#### Frontend
```bash
npm run lint
npm run build
npm run preview
```

#### Backend
- Test with curl or Postman
- Try various grid sizes
- Verify all algorithms work
- Check error handling

## Code Style

### Frontend (JavaScript/JSX)
- Use ES6+ syntax
- Use camelCase for variables and functions
- Use PascalCase for components
- Use meaningful names (avoid `x`, `y`, `tmp`)
- Add comments for complex logic
- Keep lines under 100 characters

Example:
```jsx
// Good
function PathfindingVisualizer() {
  const [isRunning, setIsRunning] = useState(false);
  
  return (
    <div className="visualizer">
      {/* content */}
    </div>
  );
}
```

### Backend (C++)
- Use camelCase for variables and functions
- Use UPPER_CASE for constants
- Use meaningful names
- Add comments for algorithms
- Use appropriate data structures

Example:
```cpp
// Good
PathfindingResult aStar(const Grid& grid, Point start, Point end, bool allowDiagonal) {
    // Implementation
    return {visited, path};
}
```

## Pull Request Process

### Before Submitting

1. **Create a new branch** from `main`
2. **Test thoroughly** - All changes must be tested
3. **Run linter** - Ensure code quality (`npm run lint` for frontend)
4. **Update documentation** - If features or APIs change
5. **Commit with clear messages**:
   ```bash
   git commit -m "feat: add A* algorithm"
   # or
   git commit -m "fix: correct diagonal movement bug"
   ```

### Submitting Your PR

1. Push to your fork:
   ```bash
   git push origin your-branch-name
   ```

2. Open a Pull Request on GitHub with:
   - Clear title describing the change
   - Description of what changed and why
   - Reference to any related issues (`Closes #123`)
   - Screenshots if UI changes

3. PR Title Format:
   ```
   feat: add new algorithm (Bidirectional Search)
   fix: correct pathfinding on wrapped grids
   docs: update API documentation
   ```

### PR Description Template

```markdown
## Description
Brief description of changes.

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Documentation update
- [ ] Performance improvement

## Related Issues
Closes #(issue number)

## How to Test
Steps to verify the changes work correctly.

## Screenshots (if applicable)
Add images showing the changes.

## Checklist
- [ ] Code follows style guidelines
- [ ] Changes are well-commented
- [ ] Documentation is updated
- [ ] Tests pass locally
- [ ] No new warnings generated
```

## Commit Message Guidelines

Use clear, descriptive commit messages:

```
feat: add Bidirectional Search algorithm
fix: correct diagonal movement calculation
docs: update backend setup instructions
refactor: simplify grid rendering logic
perf: optimize A* heuristic computation
```

## Adding a New Algorithm

### Backend Steps

1. **Add to pathfinding.h**:
   ```cpp
   PathfindingResult bidirectionalSearch(const Grid& grid, Point start, Point end, bool diagonal);
   ```

2. **Implement in pathfinding.cpp**:
   ```cpp
   PathfindingResult bidirectionalSearch(const Grid& grid, Point start, Point end, bool diagonal) {
       // Algorithm implementation
       return {visited, path};
   }
   ```

3. **Update main.cpp** to handle the algorithm

4. **Update API.md** with algorithm documentation

### Frontend Steps

1. **Add algorithm option** to the UI dropdown
2. **Update algorithm selection** logic
3. **Test with the backend**
4. **Update frontend README.md**

### Documentation

Update [backend/src/API.md](backend/src/API.md) with:
- Algorithm name and description
- Time and space complexity
- Example use case

## Reporting Bugs

### Bug Report Template

```markdown
## Description
Clear and concise description of the bug.

## Steps to Reproduce
1. Step 1
2. Step 2
3. ...

## Expected Behavior
What should happen.

## Actual Behavior
What actually happens.

## Environment
- OS: Windows/Linux/macOS
- Browser: Chrome/Firefox/Safari/Edge
- Node version: (for frontend)
- C++ compiler: (for backend)

## Screenshots
If applicable, add screenshots.
```

## Feature Requests

### Feature Request Template

```markdown
## Description
Clear description of the feature.

## Motivation
Why would this feature be useful?

## Proposed Solution
How could it be implemented?

## Alternatives
Are there other approaches?
```

## Community

- Be respectful and constructive
- Help other contributors
- Welcome feedback on your contributions
- Answer questions if you know the answer

## Questions?

- Check existing [issues](../../issues)
- Read the [documentation](README.md)
- Create a new issue with `question` label

## License

By contributing, you agree that your contributions will be licensed under the same license as the project.

---

Thank you for contributing to PathFinding Visualizer! 🎉
