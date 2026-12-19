ARG BASE_IMAGE=debian:bookworm-slim
FROM ${BASE_IMAGE} AS builder

RUN mkdir -p /tmp /var/tmp && chmod 1777 /tmp /var/tmp
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential \
        cmake \
        libssl-dev \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src

RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build /build --config Release

ARG BASE_IMAGE=debian:bookworm-slim
FROM ${BASE_IMAGE}

RUN mkdir -p /tmp /var/tmp && chmod 1777 /tmp /var/tmp
RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        libssl3 \
        ca-certificates \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --system --create-home --uid 10001 appuser

WORKDIR /opt/c-jas-cwe-sample

# Keep the C sources in the image so repository and image scans can inspect
# the planted CWE fixtures, and ship the packaged binary next to them.
COPY --from=builder /build/jas_cwe_demo /usr/local/bin/jas_cwe_demo
COPY include ./include
COPY src ./src
COPY CMakeLists.txt README.md ./

RUN chown -R appuser:appuser /opt/c-jas-cwe-sample /usr/local/bin/jas_cwe_demo

USER appuser

# Default path prints usage and does not execute the vulnerable fixtures.
ENTRYPOINT ["/usr/local/bin/jas_cwe_demo"]
