FROM --platform=linux/amd64 python:3.12-slim

ENV UFBT_HOME=/opt/ufbt \
    PYTHONDONTWRITEBYTECODE=1 \
    PYTHONUNBUFFERED=1

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        bzip2 ca-certificates curl git libusb-1.0-0 xz-utils && \
    rm -rf /var/lib/apt/lists/*
RUN pip install --no-cache-dir ufbt

# Use older branch to be compatible with Momentum:
ARG UFBT_BRANCH=1.4.3
RUN ufbt update -b "${UFBT_BRANCH}" && ufbt -h

WORKDIR /workspace

CMD ["ufbt"]
