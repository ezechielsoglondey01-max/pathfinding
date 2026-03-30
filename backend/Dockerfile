# Backend C++ - Multi-stage build
# Stage 1: Builder - Compilation
FROM gcc:13 AS builder

WORKDIR /app

# Installer les dépendances de build
RUN apt-get update && apt-get install -y --no-install-recommends make g++ && rm -rf /var/lib/apt/lists/*

# Copier les sources
COPY src/ ./src/

# Builder l'application
WORKDIR /app/src
RUN make

# Stage 2: Runtime
FROM gcc:13

WORKDIR /app

# Remove unnecessary build tools, keep only runtime libs
RUN apt-get update && apt-get remove -y --auto-remove g++ make && rm -rf /var/lib/apt/lists/*

# Créer un utilisateur non-root
RUN useradd -m -u 1001 appuser

# Copier l'exécutable depuis le builder
COPY --from=builder --chown=appuser:appuser /app/src/pathfinding_server /app/pathfinding

# Utiliser l'utilisateur non-root
USER appuser

# Exposer le port
EXPOSE 8080

# Démarrer l'application
CMD ["/app/pathfinding"]
