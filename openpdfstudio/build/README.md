# Build files from pdfium-binaries

The files in this folder, except this README, are copied from
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) at commit
`e70c28b09ea0bd74b72f8a2f846d325e5c2c9982` (2026-12-13), with the same relative paths. Three lines are changed (below);
everything else is byte for byte as there. They are licensed under the MIT licence in `LICENSE` (Copyright
2014-2025 Benoit Blanchon). The workflows that run them, `.github/workflows/build.yml` and `build-one.yml` at the
repository root, are adapted from the files of the same name at that commit.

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
- `steps/01-install.sh`, the `mac|ios` line: `xcode-select` runs only when `DEVELOPER_DIR` is not set. The self-hosted
  Mac sets it, so the build needs no `sudo` there.
- `patches/win/resources.rc`, the `FileDescription` line: `PDFium (compiled by github.com/Hendrik-W-Hansen/pdfium)`.

Everything else that differs from bblanchon's build (the branch and commit, the working folder, the three targets)
is in the workflow files.

## Taking in later changes of pdfium-binaries

When moving to a new PDFium branch, list what bblanchon changed since the commit above:

```bash
gh api repos/bblanchon/pdfium-binaries/compare/e70c28b09ea0bd74b72f8a2f846d325e5c2c9982...master --jq '.files[].filename'
```

Copy the changed files that this folder holds, keep the three changed lines, update the commit in this README and in
the header comments of `build.yml` and `build-one.yml`, and build. The build patches stay patch files applied at
build time; they never become commits in PDFium's code.
