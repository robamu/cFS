# Shortcuts for the bundle's native_std build config (see README.md).

config := "native_std"

default: build

configure:
    make {{config}}.prep

build:
    make {{config}}.install

test:
    make {{config}}.runtest

# core-cpu1 must run from its install directory to find the startup script.
run: build
    cd build-{{config}}/exe/cpu1 && ./core-cpu1

clean:
    make {{config}}.distclean
