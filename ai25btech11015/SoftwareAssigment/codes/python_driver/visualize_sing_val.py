import numpy as np
import matplotlib.pyplot as plt
from PIL import Image
import os 

img_name = "einstein.jpg"  # replace with your image path
img_name = input("Enter image name with extension (nothing for einstein.jpg): ")
if not img_name:
    img_name = "einstein.jpg"
img = Image.open(os.path.join(os.path.dirname(__file__), ".." ,".." , "figs" ,img_name))


print("Processing grayscale image...")
img = img.convert("L")
A = np.array(img, dtype=np.float64)  # shape (m, n)

# Suppose A is your grayscale image matrix
U, S, Vt = np.linalg.svd(A)
print(S[:50])
plt.figure(figsize=(8,4))
plt.bar(range(1, 51), S[:50])  # first 50 singular values
plt.title("Distribution of Singular Values")
plt.xlabel("Singular Value Index (Rank)")
plt.ylabel("Magnitude of Singular Value")
plt.grid(axis='y', linestyle='--', alpha=0.7)
plt.tight_layout()
plt.savefig(os.path.join(os.path.dirname(__file__), "..","..", "figs", "singular_values_bar.png"), dpi=300)
print(f"Saved plot to: {os.path.join(os.path.dirname(__file__), '..','..', 'figs', 'singular_values_bar.png')}")
plt.show()
