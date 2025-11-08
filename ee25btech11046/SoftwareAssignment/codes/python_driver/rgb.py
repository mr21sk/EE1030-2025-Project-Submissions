from PIL import Image
import numpy as np
image_path = "../../figs/panda/panda.jpg"
img = Image.open(image_path)
img_array = np.array(img)
R = img_array[:, :, 0]
G = img_array[:, :, 1]
B = img_array[:, :, 2]
UR, sigmaR, VR = np.linalg.svd(R, full_matrices=False)
UG, sigmaG, VG = np.linalg.svd(G, full_matrices=False)
UB, sigmaB, VB = np.linalg.svd(B, full_matrices=False)
k = 400
R_reconstructed = UR[:, :k] @ np.diag(sigmaR[:k]) @ VR[:k, :]
G_reconstructed = UG[:, :k] @ np.diag(sigmaG[:k]) @ VG[:k, :]
B_reconstructed = UB[:, :k] @ np.diag(sigmaB[:k]) @ VB[:k, :]
FR = np.linalg.norm(R - R_reconstructed) / np.linalg.norm(R)
FG = np.linalg.norm(G - G_reconstructed) / np.linalg.norm(G)
FB = np.linalg.norm(B - B_reconstructed) / np.linalg.norm(B)
print((FR + FG + FB) / 3)
img_array = np.stack((R_reconstructed, G_reconstructed, B_reconstructed), axis = -1)
img_reconstructed = Image.fromarray(np.clip(img_array, 0, 255).astype(np.uint8))
img_reconstructed.save("../../figs/panda/outputpy400.jpg")
