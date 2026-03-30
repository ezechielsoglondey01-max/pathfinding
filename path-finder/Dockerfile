# Frontend React - Multi-stage build pour optimisation
# Stage 1: Builder - Installe les dépendances et build l'app
FROM node:20-alpine AS builder

WORKDIR /app

# Copier les fichiers de dépendances
COPY package*.json ./

# Installer les dépendances
RUN npm ci

# Copier le code source
COPY . .

# Build l'application React avec Vite
RUN npm run build

# Stage 2: Runtime - Image optimisée pour production
FROM node:20-alpine

WORKDIR /app

# Créer un utilisateur non-root pour plus de sécurité
RUN addgroup -g 1001 -S nodejs && adduser -S nodejs -u 1001

# Installer serve pour servir les fichiers statiques
RUN npm install -g serve

# Copier les fichiers compilés depuis le builder
COPY --from=builder --chown=nodejs:nodejs /app/dist ./dist

# Utiliser l'utilisateur non-root
USER nodejs

# Exposer le port
EXPOSE 5173

# Démarrer l'application statique avec serve
ENV NODE_ENV=production
CMD ["serve", "-s", "dist", "-l", "5173"]
