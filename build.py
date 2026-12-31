"""Build the same C++17 game for a console, tests, or an offline itch.io page."""
import argparse
from base64 import b64encode
import os
from pathlib import Path
import subprocess
from zipfile import ZipFile, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parent
OUT = ROOT / "build"
CORE = ["decay/" + unit + ".cpp" for unit in ("Game", "World", "Player", "View")]
FLAGS = ["-std=c++17", "-Wall", "-Wextra", "-Werror", "-Idecay"]
SDK = "emscripten/emsdk:4.0.10@sha256:90b757eb11fa9a0e3ce4d2d9f76d932a56018e4accc37b5a28b2783751e60eb7"


def run(*args):
    """Stop packaging on a failed compiler or test."""
    subprocess.run(args, cwd=ROOT, check=True)


def package(filename, file):
    """Keep the entry point at the ZIP root."""
    with ZipFile(OUT / filename, "w", ZIP_DEFLATED, compresslevel=9) as archive:
        archive.write(file, file.name)
        archive.write(ROOT / "LICENSE", "LICENSE")


def web(docker):
    """Embed the WASM and all artwork for offline play and sandboxed iframes."""
    command = ["em++", *FLAGS, "-Oz", "-sSINGLE_FILE=1", "-sENVIRONMENT=web",
               "-sEXPORTED_RUNTIME_METHODS=UTF8ToString", "--no-entry", *CORE,
               "web/bridge.cpp", "-o", "build/decay.js"]
    if docker:
        command = ["docker", "run", "--rm", "--network=none",
                   "-v", f"{ROOT}:/src:ro", "-v", f"{OUT}:/src/build",
                   "-w", "/src", SDK, *command]
    run(*command)
    bundle()


def bundle():
    """Repackage the front end after changing only the web template."""
    html = (ROOT / "web/index.html").read_text(encoding="utf-8")
    for marker, source in [("STYLE", "web/style.css"), ("LANDSCAPE", "web/landscape.js"),
                           ("INPUT", "web/game.js"), ("GAME", "build/decay.js")]:
        html = html.replace("%%" + marker + "%%", (ROOT / source).read_text(encoding="utf-8"))
    font = (ROOT / "web/woodcut.woff2").read_bytes()
    html = html.replace("%%FONT%%", b64encode(font).decode("ascii"))
    page = OUT / "index.html"
    page.write_text(html, encoding="utf-8")
    package("Decay-web.zip", page)


def native(test):
    """Use MinGW for a portable Windows executable or g++ on Linux for development."""
    compiler = os.getenv("CXX", "g++")
    suffix = ".exe" if os.name == "nt" else ""
    file = OUT / (("tests" if test else "Decay") + suffix)
    if test:
        run(compiler, *FLAGS, "-D_GLIBCXX_DEBUG", *CORE, "tests/game.cpp", "-o", file)
        run(file)
    else:
        options = ["-static", "-s"] if suffix else []
        run(compiler, *FLAGS, "-O2", *options, *CORE, "decay/main.cpp", "-o", file)
        if suffix:
            package("Decay-windows.zip", file)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=["web", "native", "test"])
    parser.add_argument("--docker", action="store_true", help="build web in the pinned Emscripten image")
    args = parser.parse_args()
    OUT.mkdir(exist_ok=True)
    if args.target == "web":
        web(args.docker)
    else:
        native(args.target == "test")
