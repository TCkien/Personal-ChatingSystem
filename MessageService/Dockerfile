# ===== Build stage =====
FROM ubuntu:22.04 AS builder

# Install compiler + MySQL connector
RUN apt-get update && apt-get install -y \
    g++ \
    libmysqlcppconn-dev \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy source code
COPY src ./src

# Compile friend service
RUN g++ -std=c++17 -g \
    src/*.cpp \
    src/Service/*.cpp \
    src/Repository/*.cpp \
    -I src/Utility \
    -o message_service \
    -lpthread \
    -lmysqlcppconn

# ===== Runtime stage =====
FROM ubuntu:22.04

# Install runtime MySQL connector
RUN apt-get update && apt-get install -y \
    libmysqlcppconn8v5 \
    libssl3 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy binary from build stage
COPY --from=builder /app/message_service .

EXPOSE 9001

CMD ["./message_service"]