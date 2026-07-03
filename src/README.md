# src/painlessMesh

The `painlessMesh/` directory contains the official [painlessMesh](https://gitlab.com/painlessMesh/painlessMesh) project as an **upstream Git submodule**.

## Rules

- **Never modify** any file inside `painlessMesh/`.
- The submodule is pinned to a specific upstream tag (`v1.5.7`).
- Future upstream releases are supported by updating the submodule pointer after certification.
- Linux support is implemented entirely outside this directory under `../platform/linux/`.

## Upstream Examples & Tests

The upstream project includes its own examples and tests under:

- `src/painlessMesh/examples/`
- `src/painlessMesh/test/`

These belong to the upstream project and are not part of this compatibility layer.
