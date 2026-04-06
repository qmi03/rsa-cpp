FROM alpine:3.21 AS builder

RUN echo "http://dl-cdn.alpinelinux.org/alpine/edge/community" >> /etc/apk/repositories

# Install build dependencies
RUN apk add --no-cache \
    clang \
    clang-dev \
    libntl-dev \
    gmp-dev \
    pkgconf \
    just \
    bash

WORKDIR /app

COPY . .

RUN mkdir -p /app/bin

# Build once during image creation
RUN just build

# ====================== RUNTIME STAGE ======================
FROM alpine:3.21

# Enable edge/community for runtime library
RUN echo "http://dl-cdn.alpinelinux.org/alpine/edge/community" >> /etc/apk/repositories

RUN apk add --no-cache \
    libntl \
    gmp

WORKDIR /app

# Copy only the compiled binary
COPY --from=builder /app/bin/main /app/bin/main

# Run the binary directly (no just needed at runtime)
CMD ["/app/bin/main"]
