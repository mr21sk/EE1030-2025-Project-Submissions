# svd_driver.py
import numpy as np
from PIL import Image
import matplotlib.pyplot as plt
import ctypes
import os
import time


libname = os.path.join(os.path.dirname(__file__), "libsvd.so")
lib = ctypes.CDLL(libname)

# in the c code : void svd_truncated(const double* A_in, int m, int n, int k, double* A_out);
lib.svd_truncated.argtypes = (ctypes.POINTER(ctypes.c_double),
                              ctypes.c_int, ctypes.c_int, ctypes.c_int,
                              ctypes.POINTER(ctypes.c_double))
lib.svd_truncated.restype = ctypes.c_double

def compress_with_c(A: np.ndarray, k: int) -> np.ndarray:
    """Call C function to compute A_k via truncated SVD (k components)."""
    m, n = A.shape
    A_flat = A.astype(np.float64).ravel() # flattens to 1d array
    out = np.zeros(m * n, dtype=np.float64)

    # create ctypes pointers (to arrays)
    A_c = (ctypes.c_double * (m*n))(*A_flat.tolist())
    out_c = (ctypes.c_double * (m*n))(*([0.0] * (m*n)))

    st = time.time()
    error = lib.svd_truncated(A_c, m, n, k, out_c)
    et = time.time()
    print(f"Compression runtime (C): {et - st:.4f}s")

    # copy back
    out = np.array(out_c[:])
    return out.reshape((m, n)),error

def show_results(A_orig, reconstructions, ks, is_rgb=False, save_path="compression_results_c.png"):
    """Plot original and reconstructions in a grid"""
    ncols = len(reconstructions) + 1
    plt.figure(figsize=(4*ncols, 4))
    plt.subplot(1, ncols, 1)
    if is_rgb:
        plt.imshow(np.clip(A_orig, 0, 255).astype(np.uint8))
    else:
        plt.imshow(A_orig, cmap='gray', vmin=0, vmax=255)
    plt.title("Original")
    plt.axis('off')

    for i, (Arec, k) in enumerate(zip(reconstructions, ks), start=2):
        plt.subplot(1, ncols, i)
        if is_rgb:
            plt.imshow(np.clip(Arec, 0, 255).astype(np.uint8))
        else:
            plt.imshow(np.clip(Arec, 0, 255), cmap='gray', vmin=0, vmax=255)
        plt.title(f"k={k}")
        plt.axis('off')
    
    plt.tight_layout()
    plt.savefig(save_path, dpi=150, bbox_inches='tight')
    print(f"\nPlot saved to: {save_path}")
    

def frobenius_norm(A, B):
    return np.linalg.norm(A - B, 'fro')

def main(img_name="globe.jpg",is_rgb=False,ks=[5,10,20,50,100]):
    """ Loads image , calls C func """
    img = Image.open(os.path.join(os.path.dirname(__file__),
                                  "..","figs",img_name))
    
    # Convert image to matrix A
    if is_rgb:
        A = np.array(img, dtype=np.float64)  # shape (height, width, 3)
    else:
        A = np.array(img.convert('L'), dtype=np.float64)  # shape (height, width)

    reconstructions = []
    errors = []
    runtimes = []

    for k in ks:
        print(f"For k={k} ...")
        start_time = time.time()
        
        if is_rgb:
            # Process each RGB channel separately
            Ak = np.zeros_like(A)
            total_err = 0.0
            for channel in range(3):
                Ak[:, :, channel],err = compress_with_c(A[:, :, channel], k)
                total_err += err/3 
    
        else:
            # Process grayscale
            Ak, err = compress_with_c(A, k)
            err_py = frobenius_norm(A, Ak)
            print(f"Frobenius error (C) : {err:.4f} , Frobenius error (Python) : {err_py:.4f}")
        
        runtime = time.time() - start_time
        reconstructions.append(Ak)
        runtimes.append(runtime)
        # print(f"k={k}, Average Frobenius error = {err:.4f}, Runtime = {runtime:.4f}s")


    show_results(A, reconstructions, ks, is_rgb, save_path= 
                 os.path.join(os.path.dirname(__file__), 
                              f"../figs/results_{img_name}"))

    # print summary errors

    for k,t in zip(ks, runtimes):
        print(f"k={k:4d}  RunTime : {t:.4f}s")

if __name__ == "__main__":
    # Black and white images
    # for img_name in ["einstein.jpg","globe.jpg","greyscale.png"]:
    #     print(f"\n\nProcessing BW image: {img_name}\n")
    #     main(img_name=img_name,ks=[5,10,20,50],is_rgb=False)
    
    # # for RGB image
    for img_name in ["birds.jpeg","rick.jpeg"] :
        print(f"\n\nProcessing RGB image: {img_name}\n")
        main(img_name=img_name, is_rgb=True, ks=[5,10,20,50])
