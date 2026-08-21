# AGENTS.md

## Repository overview

This repository builds `etcd-cpp-apiv3`, a C++ client library for the etcd v3
API. It supports both synchronous and asynchronous clients.

- `etcd/`: installed public headers.
- `etcd/v3/`: lower-level v3 API types and actions.
- `src/`: library implementations; `src/v3/` mirrors `etcd/v3/`.
- `proto/`: protobuf sources and CMake generation rules.
- `tst/`: Catch-based integration and regression tests.
- `cmake/`: dependency discovery and protobuf generation helpers.
- `security-config/`: scripts and configuration for TLS tests.

Keep public declarations and their implementations synchronized. Changes to a
public header may affect downstream source and binary compatibility.

## Build requirements

The build uses CMake and requires OpenSSL, Protobuf, gRPC, `protoc`, and the
gRPC C++ plugin. The default asynchronous build also requires cpprestsdk (and
its Boost dependency). Configure with `BUILD_ETCD_CORE_ONLY=ON` to build only
the synchronous runtime without cpprestsdk.

Use an out-of-source build directory. A typical build is:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DETCD_CMAKE_CXX_STANDARD=17
cmake --build build --config Debug --parallel
```

The project option is spelled `ETCD_CMAKE_CXX_STANDARD`; if compatibility with
existing CI is preferred, `-DCMAKE_CXX_STANDARD=17` together with
`-DCMAKE_CXX_STANDARD_REQUIRED=ON` is also supported.

Important options:

- `BUILD_ETCD_TESTS=ON`: build all tests; this forces the asynchronous runtime.
- `BUILD_ETCD_CORE_ONLY=ON`: synchronous-only library.
- `BUILD_SHARED_LIBS=OFF`: build static libraries.
- `BUILD_WITH_NO_EXCEPTIONS=ON`: compile without C++ exceptions.
- `ETCD_W_STRICT=OFF`: disable warnings-as-errors on non-MSVC compilers.

On Windows, use the dependency toolchain supplied by the surrounding project
(commonly vcpkg) and pass its CMake toolchain file during configuration. Do not
assume CMake, a compiler, or vcpkg is available on `PATH`; discover the active
developer environment first.

## Testing

Tests are integration-heavy and generally connect to etcd at
`http://127.0.0.1:2379`. Start an isolated local etcd server before running the
suite, and do not point tests at a shared or production cluster.

Configure and run the suite with:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_ETCD_TESTS=ON -DCMAKE_CXX_STANDARD=17 -DCMAKE_CXX_STANDARD_REQUIRED=ON
cmake --build build --config Debug --parallel
ctest --test-dir build -C Debug --output-on-failure
```

The equivalent project target is:

```sh
cmake --build build --config Debug --target check
```

During development, run the smallest relevant test executable first, then the
full suite when dependencies and a local etcd server are available. TLS,
authentication, election, lock, watcher, keep-alive, and member tests may need
additional setup; consult the matching CI steps in `.github/workflows/`.

If the environment lacks the required toolchain or services, report that
clearly instead of claiming tests passed.

## Generated files

Edit `.proto` sources, not generated `*.pb.h` or `*.pb.cc` files. Generated
protobuf outputs belong under the build tree and are ignored by Git. Do not
commit `build/`, `default.etcd/`, `compile_commands.json`, or local caches.

## Coding conventions

- Preserve C++11 compatibility unless a task explicitly raises the minimum.
- Follow `.clang-format`; C++ sources use two-space indentation.
- Format changed C++ files only. The CMake formatting target is
  `etcd_cpp_apiv3_clformat` when `clang-format` is installed.
- Match existing naming, namespace, include ordering, and conditional-platform
  patterns in the file being edited.
- Keep Windows and Unix behavior aligned. Guard platform-specific headers and
  APIs with the existing `_WIN32`, `MSVC`, `UNIX`, and `APPLE` conventions.
- Avoid unrelated cleanup in focused fixes.
- Add or update tests in `tst/` for observable behavior changes.
- Update `README.md` when adding or changing public API usage.

## Contribution checks

Before handing off a change:

1. Review `git diff --check` and `git diff` for accidental or generated edits.
2. Build every configuration materially affected by the change when the
   required toolchain is available.
3. Run relevant tests against an isolated etcd server, followed by the full
   suite when practical.
4. State exactly which builds and tests ran, including any skipped checks and
   the reason.

Preserve existing user changes in the worktree. Do not rewrite history,
discard unrelated edits, or delete build/data directories unless the user has
explicitly requested it and the exact target has been verified.
