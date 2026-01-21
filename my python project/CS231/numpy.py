import numpy as np
import matplotlib
matplotlib.use('TkAgg')
import matplotlib.pyplot as plt
from skimage import data
from scipy import ndimage
from scipy.linalg import lstsq
import time
from image_degradation import add_gaussian_noise
from utils import calculate_psnr, calculate_ssim


# TODO: Implement least_squares_denoising function
def least_squares_denoising(
    noisy_image: np.ndarray, window_size: int = 5, poly_degree: int = 2
) -> np.ndarray:
    """
    使用最小二乘法的滑动窗口进行图像去噪

    参数:
        noisy_image: 含噪声的输入图像
        window_size: 滑动窗口的大小（如5表示5x5窗口）
        poly_degree: 多项式拟合的最高次数

    返回:
        去噪后的图像
    """
    is_color = (len(noisy_image.shape) == 3)

    if is_color:
        channels = noisy_image.shape[2]
    else:
        channels = 1
        noisy_image = noisy_image[..., None]

    r = window_size // 2
    padded = np.pad(noisy_image, ((r, r), (r, r), (0, 0)), mode='reflect')

    new_h, new_w = noisy_image.shape[:2]
    denoised = np.zeros_like(noisy_image, dtype=np.float64)

    terms = [(i, j) for i in range(poly_degree + 1) for j in range(poly_degree + 1 - i)]
    num_terms=len(terms)

    for i in range(new_h):
        for j in range(new_w):
            for c in range(channels):
                patch = padded[i:i + window_size, j:j + window_size, c].astype(np.float64)
                dx = np.arange(-r, r + 1)
                dy = dx.copy()
                dx_grid, dy_grid = np.meshgrid(dx, dy, indexing='xy')

                G_matrix = np.zeros((num_terms, num_terms))
                d_vector = np.zeros(num_terms)

                for row in range(num_terms):
                    a_row, b_row = terms[row]
                    # d向量
                    d_term = np.sum(patch * (dx_grid ** a_row) * (dy_grid ** b_row))
                    d_vector[row] = d_term
                    #G对应的那一行
                    for col in range(num_terms):
                        a_col, b_col = terms[col]
                        G_element = np.sum((dx_grid ** (a_row + a_col)) *
                                           (dy_grid ** (b_row + b_col)))
                        G_matrix[row, col] = G_element

                try:
                    a = np.linalg.solve(G_matrix, d_vector)
                except np.linalg.LinAlgError:
                    a = np.linalg.lstsq(G_matrix, d_vector, rcond=None)[0]

                denoised[i, j, c] = a[0]

    denoised = np.clip(denoised, 0, 255).astype(np.uint8)

    if not is_color:
        denoised = denoised[..., 0]

    return denoised


def gaussian_filter_denoising(
    noisy_image: np.ndarray, sigma: float = 1.0
) -> np.ndarray:
    """
    使用高斯滤波进行图像去噪

    参数:
        noisy_image: 含噪声的输入图像
        sigma: 高斯滤波的标准差

    返回:
        去噪后的图像
    """
    is_color = len(noisy_image.shape) == 3

    if is_color:
        denoised_image = np.zeros_like(noisy_image)
        for c in range(noisy_image.shape[2]):
            denoised_image[:, :, c] = ndimage.gaussian_filter(
                noisy_image[:, :, c], sigma=sigma
            )
    else:
        denoised_image = ndimage.gaussian_filter(noisy_image, sigma=sigma)

    return denoised_image.astype(np.uint8)


def display_results(
    original: np.ndarray,
    noisy: np.ndarray,
    ls_denoised: np.ndarray,
    gaussian_denoised: np.ndarray,
) -> None:
    """
    显示原始图像、含噪声图像和去噪后的图像，以及评估指标

    参数:
        original: 原始图像
        noisy: 含噪声的图像
        ls_denoised: 使用最小二乘法去噪后的图像
        gaussian_denoised: 使用高斯滤波去噪后的图像
    """
    plt.figure(figsize=(15, 10))

    plt.subplot(2, 2, 1)
    plt.imshow(
        original if len(original.shape) == 3 else original,
        cmap="gray" if len(original.shape) == 2 else None,
    )
    plt.title("Original Image")
    plt.axis("off")

    plt.subplot(2, 2, 2)
    plt.imshow(
        noisy if len(noisy.shape) == 3 else noisy,
        cmap="gray" if len(noisy.shape) == 2 else None,
    )
    plt.title("Noisy Image")
    plt.axis("off")

    plt.subplot(2, 2, 3)
    plt.imshow(
        ls_denoised if len(ls_denoised.shape) == 3 else ls_denoised,
        cmap="gray" if len(ls_denoised.shape) == 2 else None,
    )
    plt.title("Least Squares Denoised")
    plt.axis("off")

    plt.subplot(2, 2, 4)
    plt.imshow(
        gaussian_denoised if len(gaussian_denoised.shape) == 3 else gaussian_denoised,
        cmap="gray" if len(gaussian_denoised.shape) == 2 else None,
    )
    plt.title("Gaussian Filter Denoised")
    plt.axis("off")

    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    print("Load Image")
    original_image = data.astronaut()
    noise_std = 15
    noisy_image = add_gaussian_noise(original_image, std=noise_std)

    best_ls_params = {"window_size": 5, "poly_degree": 2}
    best_gaussian_params = {"sigma": 1.0}

    print(
        f"Least Squares Denoising (window_size={best_ls_params['window_size']}, poly_degree={best_ls_params['poly_degree']})"
    )
    start_time = time.time()
    ls_denoised_image = least_squares_denoising(
        noisy_image,
        window_size=best_ls_params["window_size"],
        poly_degree=1,
    )
    ls_time = time.time() - start_time
    print(f"   Least Squares Denoising: {ls_time:.2f}s")

    print(f"Gaussian Filter (sigma={best_gaussian_params['sigma']})")
    start_time = time.time()
    gaussian_denoised_image = gaussian_filter_denoising(
        noisy_image, sigma=best_gaussian_params["sigma"]
    )
    gaussian_time = time.time() - start_time
    print(f"   Gaussian Filter: {gaussian_time:.2f}s")

    print("Evaluation of Denoising Methods")
    evaluation = {
        "noisy_psnr": calculate_psnr(original_image, noisy_image),
        "noisy_ssim": calculate_ssim(original_image, noisy_image),
        "ls_psnr": calculate_psnr(original_image, ls_denoised_image),
        "ls_ssim": calculate_ssim(original_image, ls_denoised_image),
        "gaussian_psnr": calculate_psnr(original_image, gaussian_denoised_image),
        "gaussian_ssim": calculate_ssim(original_image, gaussian_denoised_image),
    }
    print(
        f"Noisy Image - PSNR: {evaluation['noisy_psnr']:.2f}dB, SSIM: {evaluation['noisy_ssim']:.4f}"
    )
    print(
        f"Least Squares Denoising - PSNR: {evaluation['ls_psnr']:.2f}dB, SSIM: {evaluation['ls_ssim']:.4f}"
    )
    print(
        f"Gaussian Filter - PSNR: {evaluation['gaussian_psnr']:.2f}dB, SSIM: {evaluation['gaussian_ssim']:.4f}"
    )

    display_results(
        original_image, noisy_image, ls_denoised_image, gaussian_denoised_image
    )
