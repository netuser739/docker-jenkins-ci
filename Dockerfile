FROM debian:bookworm-slim AS builder

RUN apt-get update && \
    apt-get install -y --no-install-recommends g++ && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY main.cpp calculator.cpp calculator.h ./

RUN g++ -std=c++17 main.cpp calculator.cpp -o app

FROM debian:bookworm-slim

RUN apt-get update && \
    apt-get upgrade -y && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=builder /app/app .

CMD ["./app"]