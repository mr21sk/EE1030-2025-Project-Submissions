import ctypes
import numpy as np
import matplotlib.pyplot as plt
from PIL import Image
import os #for file handing(saving output)

img1=Image.open("greyscale.png").convert("L")#opens the img and converts it to greyscale here L stands for Luminance

# Resize before convertion to numpy
if img1.size[0] > 200 or img1.size[1] > 200:    #if size very large 
    img1 = img1.resize((200, 200))

A = np.asarray(img1, dtype=np.float64)
A = np.ascontiguousarray(A) #Ensures that the array is stored contiguously in memory otherwise C cannot read it properly and we might get segmentation fault 
m,n = A.shape#Stores the number of rows (m) and columns (n) of the image.


lib = ctypes.CDLL("./libsvd.so")#Loads the compiled C shared library (.so file)

lib.svd_result.argtypes =[                                             #Tells Python the data types that the C function svd_reconstruct expects 
    ctypes.c_int, ctypes.c_int, ctypes.c_int,
    np.ctypeslib.ndpointer(dtype=np.float64, ndim=2, flags='C_CONTIGUOUS'),
    np.ctypeslib.ndpointer(dtype=np.float64, ndim=2, flags='C_CONTIGUOUS')
]

lib.svd_result.restype = None  #ctypes will assume the return type is an int by default. so we should tell python that it is a void functype
Arr = np.zeros_like(A)

k =int(input("enter the value of k"))
k = min(k, m, n)  # Ensure k does not exceed image dimensions
lib.svd_result(m, n, k, A, Arr)
#converting Arr to greyscale (the Arr reconstructed might not be grayscale might have values out of 0-255)
Arr -= np.min(Arr)
if np.max(Arr) != 0:
    Arr /= np.max(Arr)
Arr *= 255
error = np.linalg.norm(A - Arr, 'fro')
print(f"Frobenius error (k={k}): {error:.4f}")

plt.figure(figsize=(10, 4))
plt.subplot(1, 2, 1)  #Activates First Subplot Everything you plot next will appear in this left area until you call another subplot().
plt.imshow(A, cmap="gray")   #cmap="gray" makes python give grayscale (black-white) display
plt.title("Original")
plt.axis("off")

plt.subplot(1, 2, 2) #Activates the right area or the right pannel(subplot)
plt.imshow(Arr, cmap='gray')
plt.title(f"Reconstructed (k={k})")
plt.axis("off")
os.makedirs("output", exist_ok=True) #creates a folder named output

output_path = os.path.join("output", f"reconstructed_k{k}.png")  #Builds a full file path
plt.tight_layout()    #Adjusts spacing between subplots so tittles and plots dont overlap
plt.savefig(output_path, bbox_inches="tight", dpi=150)
plt.show()

