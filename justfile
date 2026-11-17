# Shortcuts for the bundle's native_std build config (see README.md).

config := "native_dev"

default: build

# The flight code is built in a nested CMake build, so its compile database is
# not at the top of the build dir.
configure:
    make {{config}}.prep
    ln -sf build-{{config}}/native/default_cpu1/compile_commands.json compile_commands.json

build:
    make {{config}}.install

test:
    make {{config}}.runtest

# core-cpu1 must run from its install directory to find the startup script.
run: build
    cd build-{{config}}/exe/cpu1 && ./core-cpu1

# Section sizes of an app module and the core executable. File sizes would
# include debug info.
size app="minimal_app": build
    size build-{{config}}/exe/cpu1/cf/{{app}}.so build-{{config}}/exe/cpu1/core-cpu1

clean:
    make {{config}}.distclean
