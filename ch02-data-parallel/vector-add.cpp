// Compute C_h = A_h + B_h (h stands for host)
void vector_add(float *A_h, float* B_h, float* C_h, int n) {
    for (int i = 0; i < n; i++) {
        C_h[i] = A_h[i] + B_h[i];
    }
}

int main() {
    // Mem alloc for A, B, C
    // I/O to read A, B, N elems each
    // vector_add(A, B, C, N)
}
