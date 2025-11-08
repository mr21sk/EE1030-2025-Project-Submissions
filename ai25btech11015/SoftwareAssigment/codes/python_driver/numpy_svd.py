# SVD compression using NumPy's builtin SVD
import os
import numpy as np
from PIL import Image
import matplotlib.pyplot as plt
import time


def compress_with_numpy(A: np.ndarray, k: int) -> np.ndarray:
    """
    Compute A_k via truncated SVD using NumPy (k components).
    
    SVD decomposition: A = U @ S @ V^T
    Truncated reconstruction: A_k = U[:, :k] @ S[:k, :k] @ V[:k, :]
    """
  
    # Perform full SVD
    U, S, Vt = np.linalg.svd(A, full_matrices=False)
    
    # Truncate to k components
    k = min(k, len(S))  # ensure k doesn't exceed available singular values
    
    # Reconstruct: A_k = U[:, :k] @ diag(S[:k]) @ Vt[:k, :]
    A_k = U[:, :k] @ np.diag(S[:k]) @ Vt[:k, :]
    
    return A_k


def show_results(A_orig, reconstructions, ks, is_rgb=False, save_path="../../figs/compression_results_numpy.png"):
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
    # plt.show()


def frobenius_norm(A, B):
    return np.linalg.norm(A - B, 'fro')


def main(img_path="flower.jpg", mode='RGB'):
    img = Image.open(os.path.join(os.path.dirname(__file__), ".." ,"..", "figs" ,img_path))
    
    # Check if image is RGB or grayscale
    if mode == 'RGB':
        print("Processing RGB image...")
        A = np.array(img, dtype=np.float64)  # shape (m, n, 3)
        is_rgb = True
    else:
        print("Processing grayscale image...")
        img = img.convert("L")
        A = np.array(img, dtype=np.float64)  # shape (m, n)
        is_rgb = False
    
    print(f"Image shape: {A.shape}")
    ks = [5, 10, 20, 50]  
    reconstructions = []
    errors = []
    runtimes = []

    for k in ks:
        print(f"For k={k} ...")
        start_time = time.time()
        
        if is_rgb:
            # Process each RGB channel separately
            m, n, _ = A.shape
            Ak = np.zeros_like(A)
            for channel in range(3):
                Ak[:, :, channel] = compress_with_numpy(A[:, :, channel], k)
            total_err = 0.0
            for channel in range(3):
                total_err += frobenius_norm(A[:, :, channel], Ak[:, :, channel])
            err = total_err / 3.0  # average error across channels
        else:
            # Process grayscale
            Ak = compress_with_numpy(A, k)
            err = frobenius_norm(A, Ak)
        
        runtime = time.time() - start_time
        reconstructions.append(Ak)
        errors.append(err)
        runtimes.append(runtime)
        print(f"k={k}, Average Frobenius error = {err:.4f}, Runtime = {runtime:.4f}s")

    show_results(A, reconstructions, ks, is_rgb,save_path = os.path.join(os.path.dirname(__file__), f"../../figs/results_numpy_{img_path}"))

    # print summary errors
    print("\nSummary (k, ||A-Ak||_F, Runtime):")
    for k, e, t in zip(ks, errors, runtimes):
        print(f"{k:4d}  {e:.4f}  {t:.4f}s")


if __name__ == "__main__":
    name = input("Enter image name (with extension): ")
    mode = input("Enter image mode (RGB/Grayscale): ")
    if name and mode :
        main(img_path=name, mode=mode)
    else :
        main() 