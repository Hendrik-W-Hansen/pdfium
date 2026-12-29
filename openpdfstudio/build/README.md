# Build files from pdfium-binaries

The files in this folder, except this README, are copied from
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) at commit
`e70c28b09ea0bd74b72f8a2f846d325e5c2c9982` (2026-12-13), with the same relative paths, except `steps/05-configure.sh`
and `steps/08-licenses.sh`, which are from `5f96ada51864c392a7b4d8d69424bc7d1e40850b` (2026-12-18). Two lines are
changed (below); everything else is byte for byte as there. They are licensed under the MIT licence in `LICENSE`
(Copyright 2014-2025 Benoit Blanchon). The workflows that run them, `.github/workflows/build.yml` and `build-one.yml` at
the repository root, are adapted from the files of the same name at that commit.

## Copied files

- `.gitattributes`, `.gitignore`, `LICENSE`.
- `steps/00-environment.sh` to `steps/09-test.sh`. `build.sh` and `steps/10-pack.sh` are for local builds and are
  left out.
- `patches/PDFiumConfig.cmake`, `patches/shared_library.patch`, `patches/public_headers.patch`,
  `patches/clang_rt.patch`, `patches/mac/build.patch`, `patches/win/build.patch`, `patches/win/resources.rc`.
- `example/CMakeLists.txt`, `example/example.c`.

Only what `win-x64`, `linux-x64` and `mac-arm64` without V8 need is copied: no Android, iOS, WebAssembly, musl, V8,
static-library or other-CPU patches, and none of bblanchon's nuspecs or other workflows.

## Changed lines

- `steps/02-checkout.sh`, line 3: `PDFium_URL=${PDFium_REPO_URL:-https://pdfium.googlesource.com/pdfium.git}`.
  `build.yml` sets `PDFium_REPO_URL` to this repository, so `gclient` checks out the branch the workflow runs on from
  GitHub; PDFium's `DEPS` still fetches the dependencies from Google.
- `patches/win/resources.rc`, the `FileDescription` line: `PDFium (compiled by github.com/Hendrik-W-Hansen/pdfium)`.

Everything else that differs from bblanchon's build (the branch and commit, the working folder, the three targets)
is in the workflow files.

## Taking in later changes of pdfium-binaries

Last compared up to `b7acff4fd5461dc9d3d44a2b77fcda48da2ebb92` (2026-12-28), for the move to `chromium/8230`.

- Taken: `enable_rust = true` in `steps/05-configure.sh` (PDFium does not build without Rust since `f9199d7cd`) and
  the licence of the Rust standard library in `steps/08-licenses.sh`.
- Left out, because our three targets do not need it: the musl toolchain changes (`steps/01-install.sh`,
  `steps/04-install-extras.sh`, `.gitignore`, `build.yml`), the Windows SDK for the host CPU in `steps/01-install.sh`
  (only for a 32-bit build), a 10-minute limit on the install step, and a corrected link in `libjpeg_turbo.md`
  (`steps/08-licenses.sh`).

When moving to a new PDFium branch, list what bblanchon changed since that comparison:

```bash
gh api repos/bblanchon/pdfium-binaries/compare/b7acff4fd5461dc9d3d44a2b77fcda48da2ebb92...master --jq '.files[].filename'
```

Take over what the new release needs, a whole file at a commit when that is possible, and keep the two changed lines.
Update the commits and the lists in this README (and the header comments of `build.yml` and `build-one.yml` if those
change), and build. The build patches stay patch files applied at
build time; they never become commits in PDFium's code.
