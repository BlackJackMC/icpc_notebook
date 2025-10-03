FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    curl \
    git \
    nodejs \
    npm \
    build-essential \
    gdb \
    texlive \
    texlive-latex-extra \
    texlive-fonts-recommended \
    texlive-plain-generic \
    latexmk \
    && rm -rf /var/lib/apt/lists/*

