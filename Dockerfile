FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    g++ \
    gcc \
    gdb \
    git \
    wget \
    libssl-dev \
    zlib1g-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

RUN wget https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h -O /app/httplib.h
RUN wget https://github.com/nlohmann/json/releases/download/v3.11.2/json.hpp -O /app/json.hpp

CMD ["/bin/bash"]