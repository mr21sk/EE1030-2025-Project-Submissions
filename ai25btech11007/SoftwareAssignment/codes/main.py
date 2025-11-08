Import numpy as np
import matplotlib.pyplot as plt
from matplotlib.image import imread, imsave

images = ["einstein.jpeg", "globe.jpeg", "gray.jpeg"]
k_values = [5, 20, 50, 100]

report = open("svd_report.csv", "w")
report.write("image,k,error,compression_ratio,shape\n")

print("SVD Image Compression Started\n")

for name in images:
    try:
        img = imread(name)
    except FileNotFoundError:
        print(f"{name} not found, skipping.")
        continue

    if img.dtype.kind in ('u', 'i'):
        img = img.astype(float) / 255
    if img.ndim == 3 and img.shape[2] == 4:
        img = img[:, :, :3]

    h, w = img.shape[:2]
    ch = 1 if img.ndim == 2 else img.shape[2]

    print(f"Processing {name} ({h}x{w}x{ch})...")

    svd_data = []
    if ch == 1:
        U, S, Vt = np.linalg.svd(img, full_matrices=False)
        svd_data.append((U, S, Vt))
    else:
        for c in range(ch):
            U, S, Vt = np.linalg.svd(img[:, :, c], full_matrices=False)
            svd_data.append((U, S, Vt))

    for k in k_values:
        if ch == 1:
            U, S, Vt = svd_data[0]
            Ak = (U[:, :k] * S[:k]) @ Vt[:k, :]
        else:
            Ak = np.zeros_like(img)
            for c in range(ch):
                U, S, Vt = svd_data[c]
                Ak[:, :, c] = (U[:, :k] * S[:k]) @ Vt[:k, :]

        Ak = np.clip(Ak, 0, 1)
        err = np.sqrt(np.sum((img - Ak) ** 2))
        ratio = (h * w * ch) / (ch * k * (h + w + 1))
        out = f"{name.split('.')[0]}_k{k}.jpeg"
        imsave(out, (Ak * 255).astype(np.uint8))
        report.write(f"{name},{k},{err:.8f},{ratio:.4f},{h}x{w}x{ch}\n")
        print(f"   k={k} | Error={err:.4f} | Ratio={ratio:.2f}x")

    print(f"{name} done.\n")

report.close()
print("All images processed. Report saved to svd_report.csv.")
