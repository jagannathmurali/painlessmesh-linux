# Compatibility Matrix

| Field                 | Value                                          |
|-----------------------|------------------------------------------------|
| **Upstream Version**  | v1.5.7                                         |
| **Upstream Commit**   | 79504fc152abca49751d44dd328f6dc68365f5b9       |
| **Current Branch**    | release/v1.5.7                                 |
| **Linux Platform Version** | v1.5.7-linux.1                           |
| **Status**            | Development                                    |

## Policy

- `src/` is **frozen**. No file under `src/` may be modified, patched, or replaced.
- `src/` must remain **byte-for-byte identical** to the corresponding upstream release tag.
- All Linux platform implementation exists exclusively under `platform/`.
- Every upstream release gets a new release branch (`release/<version>`) and a corresponding development branch (`linux-next`).
