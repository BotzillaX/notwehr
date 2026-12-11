# Notwehr (GTA VI, ScriptHook VI plugin) - GPL-3.0-or-later, see ../LICENSE.
# Build like any ScriptHook VI SDK mod (sdk/cmake/ShviMod.cmake), in a VS 2022 "vcvars64" shell:
#   cmake -S src -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DSHVI_SDK_ROOT=<scripthook-vi source tree>
#   cmake --build build
# Output: build/shvi/plugins/notwehr.asi -> copy to <game>\shvi\plugins\
cmake_minimum_required(VERSION 3.24)
project(notwehr VERSION 1.1.2 LANGUAGES C CXX)

set(SHVI_SDK_ROOT "D:/VIctory-build/shvi-core-bfb9a3e/src" CACHE PATH "ScriptHook VI source tree (tested: commit bfb9a3e)")
include(${SHVI_SDK_ROOT}/sdk/cmake/ShviMod.cmake)

enable_testing()
shvi_add_mod(notwehr
  SOURCES notwehr.cpp
  INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}
  NO_INSTALL
  SIM_ARGS --frames 120 --bind-all --expect "notwehr: load ABI")
target_compile_options(notwehr PRIVATE /W4)
