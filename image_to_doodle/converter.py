import sys
import random
from PIL import Image
import os
from image_preprocess import preprocess_image

def generate_header(image_path, output_path=None):
    try:
        img = Image.open(image_path)
    except Exception as e:
        print(f"Error opening image: {e}")
        return

    img = preprocess_image(img)

    img = img.convert("RGB")

    width, height = img.size
    pixels = []

    print(f"Processing image: {width}x{height}")

    for y in range(height):
        for x in range(width):
            r, g, b = img.getpixel((x, y))
            if r < 10 and g < 10 and b < 10: # filter out dark pixels
                continue

            # Add movement to pixels
            dx = random.choice([-1, 0, 1])
            dy = random.choice([-1, 0, 1])

            pixels.append(f"  {{{x}, {y}, {r}, {g}, {b}, {dx}, {dy}}}")

    header_content = f"""#ifndef DOODLE_DATA_H
#define DOODLE_DATA_H

#include <Arduino.h>

struct DoodlePixel {{
  uint8_t x;
  uint8_t y;
  uint8_t r;
  uint8_t g;
  uint8_t b;
  int8_t dx;
  int8_t dy;
}};

// Generated from {os.path.basename(image_path)}
const DoodlePixel faceData[] = {{
{',\n'.join(pixels)}
}};

const int faceDataCount = sizeof(faceData) / sizeof(faceData[0]);

#endif
"""

    if output_path:
        with open(output_path, "w") as f:
            f.write(header_content)
        print(f"Saved to {output_path}")
    else:
        print(header_content)

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python converter.py <image_file> [output_file]")
    else:
        img_file = sys.argv[1]
        out_file = sys.argv[2] if len(sys.argv) > 2 else None
        generate_header(img_file, out_file)
