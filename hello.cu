#include <cstdio>
#include <cuda_runtime.h>

__global__ void hello() {
    printf("block %d, thread %d\n", blockIdx.x, threadIdx.x);
}

int main() {
    hello<<<6, 7>>>();
    cudaDeviceSynchronize(); 
}
