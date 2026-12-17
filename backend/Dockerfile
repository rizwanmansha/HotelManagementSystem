
FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libsqlite3-dev \
    libssl-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY backend/ ./backend/

RUN mkdir -p /app/database

WORKDIR /app/backend

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

RUN cmake --build build -j2

WORKDIR /app/backend/build

EXPOSE 8080

CMD ["./HotelManagementSystem"]

