#!/usr/bin/env bash
set -euo pipefail
if [ "$#" -ne 3 ]; then
  echo "Usage: bash native-aot/build.sh OW_JAR ENTRY OUTPUT" >&2
  exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
tmp="$(mktemp -d)"
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$(dirname "$3")"
java -jar "$1" llvm "$2" "$tmp/main.ll"
case "$(uname -s)" in
  Darwin) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3)"; flags+=(-framework OpenGL) ;;
  MSYS*|MINGW*|UCRT*) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 glew)"; flags+=(-lopengl32) ;;
  *) read -r -a flags <<< "$(pkg-config --cflags --libs glfw3 gl)" ;;
esac
clang -O2 "$tmp/main.ll" "$root/native-aot/window.c" \
  "$root/native-aot/shaders.c" "$root/native-aot/frame.c" \
  "$root/native-aot/primitives.c" "$root/native-aot/assets.c" \
  "$root/native-aot/mesh.c" "$root/native-aot/texture.c" "$root/native-aot/material.c" \
  "$root/native-aot/asset_shader.c" "$root/native-aot/asset_draw.c" "$root/native-aot/skin.c" \
  "${flags[@]}" -lm -o "$3"
