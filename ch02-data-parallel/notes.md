# Notes

## Program structure

Structure of a CUDA C++ program reflects the co-existence of **a** host (CPU) and **one or more** devices (GPUs).

From the book it seems like a kernel has the following syntax

```cpp
KernelName<<<nBlk, nTid>>>
```

We can assume that the CUDA threads take very few clock cycles to generate and schedule due to efficient hardware support (unlike CPU threads).

## Memory

Devices are often hardware cards that come with its own DRAM called device global memory, or simply global memory (e.g., 5070Ti has 12GB of DRAM).

To allocate/free device memory, we use the following two API functions

`cudaMalloc()`: allocates object in the device global memory and requires two parameters

- **Address of a pointer** to the allocated object (`void**`)
- **Size** of allocated object in terms of byte.

`cudaFree()`: frees object from device global memory and requires one parameter

- **Pointer** to the freed object.

The two parameter format allow `cudaMalloc` to use the return value to indicate failure/success.

Example usage

```cpp
float *A_d;
int size = n * sizeof(float);
cudaMalloc((void**) &A_d, size);

// afterwards
cudaFree(A_d)
```

To transfer data, we use the following API function

`cudaMemcpy()`: performs memory data transfer and requires four parameters

- **Pointer** to destination
- **Pointer** to source
- **Size** in number of bytes copied
- **Type/Direction** of transfer (h->h, h->d, d->h, d->d)

Example usage

```cpp
cudaMemcpy(C_h, C_d, size, cudaMemcpyDeviceToHost);
```

Note that in general one should perform error checking and handling

```cpp
cudaError_t err = cudaMalloc((void**) &A_d, size);
if (err != cudaSuccess) {
    printf("%s in %s at line %d \n", cudaGetErrorString(err),
           __FILE__, __LINE__);
    exit(EXIT_FAILURE);
}

```

## Kernel

A kernel function specifies the code to be executed by GPU threads. Since all threads execute the same code, CUDA C++ programming is an instance of SPMD.

Grid of GPU threads are organized into a two-level hierarchy, i.e., grid = arr of thread blocks. Each block can contain up to 1024 threads (this is the value on the 5070Ti). This number is available in `blockDim`, a C++ struct with three unsigned integer fields (`x`, `y`, and `z`), which help programmer organize the threads into a one-, two-, or three-dimensional array.

In general, it is recommended that the total number of threads in a thread block is a multiple of 32 for hardware efficency reasons.

CUDA kernels also have access to `threadIdx` and `blockIdx`. It follows that we can define a unique global index `i` given by

```cpp
i = blockIdx.x * blockDim.x + threadIdx.x;
```

To define a kernel, we add the keyword `__global__` in front of our function

```cpp
__global__
void vector_add_kernel(*args) {
    // stuff
}
```

| Qualifier Keyword |  Callable From   | Executed On |        Executed By         |
| :---------------: | :--------------: | :---------: | :------------------------: |
|    `__host__`     |       Host       |    Host     |     Caller host thread     |
|   `__global__`    | Host (or Device) |   Device    | New grid of device threads |
|   `__device__`    |      Device      |   Device    |    Caller device thread    |

We can use both `__host__` and `__device__` to tell the compiler to generate two versions of object code for the same function.

To call a kernel function, one specify the number of blocks and threads per block

```cpp
vector_add_kernel<<<ceil(n / 256), 256>>>(A_d, B_d, C_d, n);
```

Note that the thread blocks can be executed in any arbitrary order. The number of thread blocks being executed in parallel depends on the GPU.

## Compilation

The code above needs to be compiled by a compiler like NVCC (NVIDIA CUDA Compiler). Here, we compile as follows

```bash
pixi run nvcc -O3 -arch=native ch02-data-parallel/vector-add.cu -o build/vector-add-gpu
```
