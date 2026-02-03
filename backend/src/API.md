# 🔌 API Backend - Pathfinding

## Endpoint Principal

```
POST /pathfinding
```

**URL complète :** `http://localhost:8080/pathfinding`

---

## Request (Requête)

**Headers :**
```
Content-Type: application/json
```

**Body (JSON) :**

| Champ | Type | Description |
|-------|------|-------------|
| `algorithm` | `string` | Algorithme à utiliser. Valeurs possibles : `"A_STAR"`, `"DIJKSTRA"`, `"BFS"`, `"DFS"`, `"GREEDY"` |
| `grid` | `number[][]` | Grille 2D où `0` = cellule libre, `1` = mur |
| `start` | `[number, number]` | Coordonnées de départ `[row, col]` |
| `end` | `[number, number]` | Coordonnées d'arrivée `[row, col]` |
| `allowDiagonal` | `boolean` | Si `true`, autorise les déplacements diagonaux |

**Exemple de requête :**
```json
{
  "algorithm": "A_STAR",
  "grid": [
    [0, 0, 0, 1, 0],
    [0, 1, 0, 1, 0],
    [0, 1, 0, 0, 0],
    [0, 0, 0, 1, 0],
    [0, 0, 0, 0, 0]
  ],
  "start": [0, 0],
  "end": [4, 4],
  "allowDiagonal": true
}
```

---

## Response (Réponse)

**Succès (HTTP 200) :**

| Champ | Type | Description |
|-------|------|-------------|
| `visited` | `[number, number][]` | Liste ordonnée des cellules visitées pendant l'exploration (pour l'animation). Format : `[[row, col], ...]` |
| `path` | `[number, number][]` | Chemin optimal trouvé du départ à l'arrivée (sans les nœuds de départ et d'arrivée). Format : `[[row, col], ...]` |

**Exemple de réponse :**
```json
{
  "visited": [
    [0, 1], [1, 0], [0, 2], [2, 0], 
    [1, 2], [2, 2], [3, 0], [3, 1], 
    [3, 2], [4, 2], [4, 3], [4, 4]
  ],
  "path": [
    [1, 0], [2, 0], [3, 0], [3, 1], 
    [3, 2], [4, 2], [4, 3]
  ]
}
```

---

## Erreurs

| Code HTTP | Description |
|-----------|-------------|
| `400` | Requête invalide (paramètres manquants/incorrects) |
| `404` | Aucun chemin trouvé |
| `500` | Erreur serveur interne |

**Exemple de réponse si aucun chemin trouvé (HTTP 404) :**
```json
{
  "visited": [[0, 1], [1, 0], [0, 2]],
  "path": []
}
```

---

## Notes Importantes

1. **Dimensions de la grille :** Le frontend utilise une grille de **20 lignes × 50 colonnes** par défaut

2. **Coordonnées :** Les coordonnées sont en `[row, col]` (0-indexed)

3. **CORS :** Le backend autorise les requêtes depuis n'importe quelle origine avec les headers :
   ```
   Access-Control-Allow-Origin: *
   Access-Control-Allow-Methods: POST, OPTIONS
   Access-Control-Allow-Headers: Content-Type
   ```

4. **Ordre des `visited` :** L'ordre est important car le frontend anime les nœuds visités séquentiellement (10ms entre chaque)

5. **Le `path` ne contient PAS** les nœuds de départ et d'arrivée (ils sont déjà marqués visuellement)

---

## Algorithmes Disponibles

| Valeur | Algorithme | Description |
|--------|------------|-------------|
| `A_STAR` | A* | Recherche avec heuristique Manhattan, optimal et performant |
| `DIJKSTRA` | Dijkstra | Explore par distance depuis le départ, garantit le chemin le plus court |
| `BFS` | Breadth-First Search | Explore niveau par niveau, garantit le chemin le plus court en nombre d'étapes |
| `DFS` | Depth-First Search | Explore en profondeur d'abord, ne garantit pas le chemin le plus court |
| `GREEDY` | Greedy Best-First Search | Utilise uniquement l'heuristique, rapide mais pas optimal |

---

## Build & Run

```bash
# Compiler
g++ -std=c++17 -Wall -O2 main.cpp pathfinding.cpp -o pathfinding_server.exe -lws2_32

# Lancer
./pathfinding_server.exe
```

Le serveur écoute sur `http://localhost:8080`
