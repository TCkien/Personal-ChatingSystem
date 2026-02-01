# ===== 1) Build stage =====
FROM ubuntu:22.04 AS builder

# Install build tools + libraries
RUN apt-get update && apt-get install -y \
    g++ \
    libmysqlcppconn-dev \
    libargon2-dev \
    libssl-dev \
    cmake \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy source code
COPY src ./src

# Compile exactly like your VSCode task
RUN g++ -std=c++17 -g \
    src/*.cpp \
    src/Service/*.cpp \
    src/Repository/*.cpp \
    src/Utility/*.cpp \
    -o user_service \
    -lpthread \
    -lmysqlcppconn \
    -largon2

# ===== 2) Runtime stage (smaller image) =====
FROM ubuntu:22.04

# Install runtime dependencies only
RUN apt-get update && apt-get install -y \
    libmysqlcppconn8v5 \
    libargon2-1 \
    libssl3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy compiled binary from builder
COPY --from=builder /app/user_service .

# Expose API port
EXPOSE 9001

# Run service
CMD ["./user_service"]
