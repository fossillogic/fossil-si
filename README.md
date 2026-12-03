# **Fossil SI by Fossil Logic**

Fossil SI is a lightweight, cross-platform C library of building blocks for AI- and SI-oriented tooling—tokenization, conversation history, anomaly checks, local search, prompt rendering, and simple agent loops. It is implemented in standard C (with thin C++ wrappers), has no external runtime dependencies, and is meant to stay small enough for CLI tools, embedded-style deployments, and other Fossil Logic projects.

## Key Features

1. **Pure C core** — Portable C11 API with optional C++ wrappers; no language runtime beyond the standard library.
2. **Zero external dependencies** — No third-party libraries to fetch, link, or ship.
3. **Cross-platform** — Aimed at consistent behavior on Linux, macOS, and Windows via Meson.
4. **Lightweight modules** — Focused primitives (NLP helpers, chat history, streaming anomaly stats, inverted index + vector metrics, prompts, agent step loop) instead of a full model stack.
5. **Modular design** — Use one sub-library or the umbrella header; integrate only what a project needs.
6. **Auditable by design** — Straightforward algorithms and explicit lifetimes so behavior is easy to inspect and test.

## Prerequisites

- **Meson Build System**: Meson `1.10.0` or newer is required. Follow the [official Meson installation guide](https://mesonbuild.com/Getting-meson.html).

## Adding Dependency

#### Adding via Meson Git Wrap

To add a git-wrap, place a `.wrap` file in `subprojects` with the Git repo URL and revision, then use `dependency('fossil-si')` in `meson.build` so Meson can fetch and build it automatically.

#### Integrate the Dependency:

Add the `fossil-si.wrap` file in your `subprojects` directory and include the following content:

```ini
[wrap-git]
url = https://github.com/fossillogic/fossil-si.git
revision = v1.0.0

[provide]
dependency_names = fossil-si
```

**Note**: For the best experience, always use the latest releases. Visit the [releases](https://github.com/fossillogic/fossil-si/releases) page for the latest versions.

## Configure Options

- **Running Tests**: Enable testing by configuring with `-Dwith_test=enabled`.

Example:

```sh
meson setup builddir -Dwith_test=enabled
```

### Tests Double as Samples

The project is designed so that **test cases serve two purposes**:

- ✅ **Unit Tests** – validate the framework’s correctness.  
- 📖 **Usage Samples** – demonstrate how to use these libraries through test cases.  

This approach keeps the codebase compact and avoids redundant “hello world” style examples.  
Instead, the same code that proves correctness also teaches usage.  

This mirrors the **Meson build system** itself, which tests its own functionality by using Meson to test Meson.  
In the same way, Fossil Logic validates itself by demonstrating real-world usage in its own tests via Fossil Test.  

```bash
meson test -C builddir -v
```

Running the test suite gives you both verification and practical examples you can learn from.

## Contributing and Support

For contributions, issues, or support, please open an issue on the project repository or visit the [Fossil Logic Docs](https://fossillogic.com/docs) for more information. Contributions and feedback are always appreciated.
