import argparse
import os
from PIL import Image


def resize_image(input_path, output_path, size):
    """
    Resize an image to the specified size (width, height).
    """
    try:
        with Image.open(input_path) as img:
            # Maintain aspect ratio if size is provided as a single value or handle as tuple
            img = img.resize(size, Image.Resampling.LANCZOS)
            img.save(output_path)
            print(f"Successfully resized {input_path} to {size} and saved to {output_path}")
    except Exception as e:
        print(f"Error resizing {input_path}: {e}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Resize an image.")
    parser.add_argument("input", help="Path to the input image")
    parser.add_argument("output", help="Path to the output image")
    parser.add_argument("width", type=int, help="Target width")
    parser.add_argument("height", type=int, help="Target height")

    args = parser.parse_args()

    resize_image(args.input, args.output, (args.width, args.height))
