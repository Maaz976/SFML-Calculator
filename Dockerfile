FROM ubuntu:22.04

RUN apt update && apt install -y \
    g++ \
    libsfml-dev

WORKDIR /app
COPY . .

RUN g++ *.cpp -o calculator -lsfml-graphics -lsfml-window -lsfml-system


CMD ["./calculator"]
