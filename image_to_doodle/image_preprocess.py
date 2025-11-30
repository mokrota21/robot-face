from PIL import Image
import os

SCREEN_DIMENSIONS = (128, 128)

def preprocess_image(image: Image):
    im_resized = image.resize(SCREEN_DIMENSIONS)
    return im_resized
