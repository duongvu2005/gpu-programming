# GPU Programming

My notes and code from working through _Programming Massively Parallel Processors: A Hands-on Approach_, 5th edition, by Wen-mei W. Hwu, David B. Kirk and Izzat El Hajj.

# Setup

Needs Linux or WSL2, [pixi](https://pixi.sh), and an NVIDIA GPU with a driver that supports CUDA 13.

```bash
pixi install
mkdir -p build
```

# Compile and run

From the repo root:

```bash
pixi run nvcc -O3 -arch=native path/to/file.cu -o build/name
./build/name
```
