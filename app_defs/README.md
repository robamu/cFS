# Mission configuration

Selected with `MISSIONCONFIG=app` in `target-configs.mk`. `sample_defs` is the unmodified NASA
example and is not used by the `native_dev` build.

Files to edit for our apps:

- `targets.cmake`: apps which are built
- `generate_startup.cmake`: apps which are started

The other files are copies from `sample_defs` which the build needs.

Run `just clean` and `just configure` after switching to another configuration folder, because the
build folder remembers the old one.
