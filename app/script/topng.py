#!/usr/bin/env python3

import argparse
import shutil
import subprocess
import sys
from pathlib import Path


def convert_with_cairosvg(input_path: Path, output_path: Path, width: int | None, height: int | None) -> bool:
    try:
        import cairosvg  # type: ignore
    except ImportError:
        return False

    kwargs = {
        "url": str(input_path),
        "write_to": str(output_path),
    }
    if width is not None:
        kwargs["output_width"] = width
    if height is not None:
        kwargs["output_height"] = height

    cairosvg.svg2png(**kwargs)
    return True


def convert_with_rsvg_convert(input_path: Path, output_path: Path, width: int | None, height: int | None) -> bool:
    exe = shutil.which("rsvg-convert")
    if exe is None:
        return False

    cmd = [exe, str(input_path), "-f", "png", "-o", str(output_path)]
    if width is not None:
        cmd.extend(["-w", str(width)])
    if height is not None:
        cmd.extend(["-h", str(height)])

    subprocess.run(cmd, check=True)
    return True


def convert_with_inkscape(input_path: Path, output_path: Path, width: int | None, height: int | None) -> bool:
    exe = shutil.which("inkscape")
    if exe is None:
        return False

    cmd = [exe, str(input_path), "--export-type=png", f"--export-filename={output_path}"]
    if width is not None:
        cmd.append(f"--export-width={width}")
    if height is not None:
        cmd.append(f"--export-height={height}")

    subprocess.run(cmd, check=True)
    return True


def convert_svg_to_png(input_path: Path, output_path: Path, width: int | None, height: int | None) -> None:
    if not input_path.exists():
        raise FileNotFoundError(f"Input file not found: {input_path}")
    if input_path.suffix.lower() != ".svg":
        raise ValueError(f"Input must be an SVG file: {input_path}")

    output_path.parent.mkdir(parents=True, exist_ok=True)

    if convert_with_cairosvg(input_path, output_path, width, height):
        return
    if convert_with_rsvg_convert(input_path, output_path, width, height):
        return
    if convert_with_inkscape(input_path, output_path, width, height):
        return

    raise RuntimeError(
        "No SVG converter available. Install one of: cairosvg (pip), librsvg (rsvg-convert), or inkscape."
    )


def main() -> int:
    parser = argparse.ArgumentParser(description="Convert SVG to PNG")
    parser.add_argument("input", help="Input SVG file path")
    parser.add_argument("output", nargs="?", help="Output PNG file path (default: same name as input)")
    parser.add_argument("--width", type=int, default=None, help="Output width in pixels")
    parser.add_argument("--height", type=int, default=None, help="Output height in pixels")

    args = parser.parse_args()

    input_path = Path(args.input)
    output_path = Path(args.output) if args.output else input_path.with_suffix(".png")

    try:
        convert_svg_to_png(input_path, output_path, args.width, args.height)
    except Exception as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    print(f"Converted: {input_path} -> {output_path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
