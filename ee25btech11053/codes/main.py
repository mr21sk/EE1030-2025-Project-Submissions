import ctypes
import numpy as np
import matplotlib.pyplot as plt
from PIL import Image

def main():
    try:
        # Load image
        img = Image.open("globe.jpg").convert('L')
        A = np.asarray(img, dtype=np.float64)
        m, n = A.shape
        
        print(f"Image loaded: {m}x{n}")

        # Load C library
        lib = ctypes.CDLL('./eigen_svd.so')

        # Define function prototype
        lib.svd_compress.argtypes = [
            ctypes.c_int, ctypes.c_int, ctypes.c_int,
            np.ctypeslib.ndpointer(dtype=np.float64, ndim=2, flags='C_CONTIGUOUS'),
            np.ctypeslib.ndpointer(dtype=np.float64, ndim=2, flags='C_CONTIGUOUS')
        ]

        # Create output array
        Arr = np.zeros_like(A)

        # Get k value
        k = int(input("Enter the value of k: "))
        
        if k <= 0 or k > min(m, n):
            print(f"k must be between 1 and {min(m, n)}")
            return

        # Call SVD compression
        print(f"Compressing image with k={k}...")
        lib.svd_compress(m, n, k, A, Arr)

        # Calculate statistics
        error = np.linalg.norm(A - Arr, 'fro')
        compression_ratio = (m * n) / (k * (m + n + 1))

        print(f"Reconstruction error: {error:.2f}")
        print(f"Compression ratio: {compression_ratio:.1f}x")

        # Display results
        plt.figure(figsize=(12, 4))

        plt.subplot(1, 3, 1)
        plt.imshow(A, cmap='gray')
        plt.title("Original Image")
        plt.axis('off')

        plt.subplot(1, 3, 2)
        plt.imshow(Arr, cmap='gray')
        plt.title(f"Compressed (k={k})")
        plt.axis('off')

        plt.subplot(1, 3, 3)
        diff = np.abs(A - Arr)
        plt.imshow(diff, cmap='hot')
        plt.title(f"Difference\nError: {error:.1f}")
        plt.axis('off')

        plt.tight_layout()
        plt.savefig(f"result.png", dpi=150, bbox_inches='tight')
        plt.show()

    except Exception as e:
        print(f"Error: {e}")
        import traceback
        traceback.print_exc()

if __name__ == "__main__":
    main()
