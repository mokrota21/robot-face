from PIL import Image

# Create a simple 2x2 image
# Top-left: Red, Top-right: Green
# Bottom-left: Blue, Bottom-right: White
img = Image.new("RGB", (2, 2))
pixels = [
    (255, 0, 0), (0, 255, 0),
    (0, 0, 255), (255, 255, 255)
]
img.putdata(pixels)
img.save("test_face.png")
print("Created test_face.png")
