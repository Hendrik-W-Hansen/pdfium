# Building and packaging the patched PDFium

Written on 2026-12-10. Updated on 2026-12-10 with the local Docker test build. Updated on 2026-12-12 with the
baseline on `chromium/8206`. Updated on 2026-12-12 for app epic 036 ("How the app gets PDFium today"); "Build",
"Package" and "Use in the app" still describe `chromium/8100` and `PDFiumCore` and are rewritten by fork epic E2. The
CI build and the packaging have not been run yet; epic 035 in the app does it and records the results (how long a
build takes, the package's place, the checks).

## How the app gets PDFium today

`OpenPdfStudio.Core.csproj` references `bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206 directly (app
epic 036), which carry the native binaries built by
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) from `chromium/8206`. The app calls PDFium
through its own bindings (`[LibraryImport]` in `OpenPdfStudio.Core/Pdfium/Native/`); `PDFiumCore` is gone. NuGet
copies `runtimes/win-x64/native/pdfium.dll` into the build and publish output; the installer and the MSIX take it
from there. Two app tests check the binary: `Every_binding_is_exported` (each binding is exported by the loaded
`pdfium.dll`) and `Loaded_pdfium_is_the_expected_build` (its file version is `161.0.8206.0`, `ExpectedPdfiumVersion` in
`NativeBindingTests`).

## Build: a fork of pdfium-binaries that checks out this repository

pdfium-binaries (MIT) already builds PDFium for every platform in GitHub Actions. Fork it on GitHub (public, so the
macOS runners are free) and change two things:

1. **Check out this fork instead of Google's PDFium.** `steps/02-checkout.sh` runs
   `gclient config --unmanaged https://pdfium.googlesource.com/pdfium.git` and
   `gclient sync -r "origin/${PDFium_BRANCH}" --no-history --shallow`. Point the URL at
   `https://github.com/Hendrik-W-Hansen/pdfium.git` and pass `openpdfstudio/8100` as the workflow's `branch` input.
   PDFium's `DEPS` still fetches its dependencies (build tools, FreeType, …) from Google, so nothing else moves.
   Our patches are then in this repository's history, not in a patch file; pdfium-binaries' own patches in
   `patches/` (shared library, public headers, Windows resources) still apply on top, as for the stock build.
2. **Build only what the app ships.** Trim `.github/workflows/build-all.yml` to `win-x64` now (runner
   `windows-2022`), and `linux-x64` and `mac-arm64` when the app goes to macOS and Linux (app epic 034). Keep
   `enable_v8` false: no V8 and no XFA, as in the stock package. Turn off `trigger.yml` (the weekly build of the
   newest release); keep `patch.yml` (it shows when pdfium-binaries' own patches stop applying).

Run "Build one" (`build-one.yml`) with `target_os` `win`, `target_cpu` `x64`, `branch` `openpdfstudio/8100` and a
`version` such as `157.0.8100.1` (the last number counts our builds). The Windows build stamps that version into
`pdfium.dll` (`patches/win/resources.rc`), so the app can check which binary it loaded.

The alternative, keeping our change as a patch file in the pdfium-binaries fork (`patches/openpdfstudio/*.patch`
plus an `apply_patch` line in `steps/03-patch.sh`), also works, but then every update means editing diff files
instead of a `git rebase` here.

### Local build (only when needed)

`build.sh` in pdfium-binaries builds one target locally, and PDFium's own `docs/getting-started.md` describes a plain
build. Both need depot_tools, a `gclient sync` of many GB and Clang. On Windows, `DEPOT_TOOLS_WIN_TOOLCHAIN=0` uses
the local Visual Studio install. For patch work use the Docker build below (`## Local test build in Docker`); the unit
tests are the fastest check:
`pdfium_unittests --gtest_filter=CPDFPageContentGeneratorTest.*`.

## Local test build in Docker

For patch work, `openpdfstudio/test.sh` builds `pdfium_unittests` and `pdfium_embeddertests` for Linux in a Docker
container and runs them. The owner allowed this local build for patch work (D1, 2026-12-10); nothing is installed on
the host. The script builds image `pdfium-build-env` (Ubuntu 24.04 with git, python3, curl, `locales` with
`da_DK.UTF-8` for an embedder test, and a few tools), keeps depot_tools, the checkout and the build in the Docker
volume `pdfium-build` (at `/work`) and binds the repository at `/src`. What gets built is the working tree as it is:
the committed state plus uncommitted and untracked changes (a patch of them is applied on a checkout in the volume).
`testing/corpus` is not fetched (`checkout_testing_corpus` is false in `/work/.gclient`); neither binary needs it.
The gn args are `is_debug=false dcheck_always_on=true pdf_is_standalone=true pdf_enable_v8=false pdf_enable_xfa=false
use_remoteexec=false is_component_build=false`.

Run from Git Bash in the repository root:

```bash
bash openpdfstudio/test.sh [gtest-filter]       # build both targets and run both binaries (filter applies to both)
bash openpdfstudio/test.sh --format <file>...   # clang-format the lines changed against HEAD in the given files
```

The last line of output is always `test.sh: done, exit <code>`. A test run ends with a summary of the exit code and
the `[  FAILED  ]` lines of each binary.

- Times (24 CPUs): the first full run, with depot_tools, `gclient sync` and the build of 1593 steps, took about
  5 minutes (16:19 to 16:24); a run with nothing to rebuild and a filter takes about 3 seconds.
- When `DEPS` differs from the one last synced in the volume (`/work/DEPS.synced`), as after a move to another
  release, the script prints `test.sh: DEPS changed, syncing and building from a clean out/Release`, removes
  `out/Release`, runs `gclient sync` and builds everything again. The move from 8100 to 8206 took 11 minutes (00:43
  to 00:54, 2026-12-12).
- The volume `pdfium-build` takes 8.5 GB. To start over: `docker volume rm pdfium-build`.
- The format mode needs one completed test run first. It uses `buildtools/linux64-format/clang-format` of the checkout
  (version 23.0.0git) and runs `git-clang-format --force ... HEAD -- <files>`, so it formats only the lines changed
  against `HEAD` and works on files with unstaged changes; the whole-file fallback was not needed. The script treats
  git-clang-format's exit code 1 ("changed lines") as success, unless stderr holds a Python traceback. Checked on
  2026-12-10: one badly formatted added line was fixed and no other line changed.

### Baseline

`chromium/8100`: run on 2026-12-10 on commit `90e757735` (its PDFium files are those of `ace16a13c`):
`pdfium_unittests` 1133 tests passed, `pdfium_embeddertests` 883 tests passed. Failing tests: None.

`chromium/8206`: run on 2026-12-12 on commit `4ab56ecde` of `openpdfstudio/8206` (its PDFium files are those of
`upstream/chromium/8206` at `9469fd74d`; the commits on top hold only fork files): `pdfium_unittests` 1266 tests
passed, `pdfium_embeddertests` 911 tests passed. Failing tests: None. `CPDFPageContentGeneratorTest` has 14 tests and
`FPDFSaveWithFontSubsetEmbedderTest` 4 on this branch.

## Package

Copy `nuget/bblanchon.PDFium.Win32.nuspec` in the pdfium-binaries fork to our own id, for example
`OpenPdfStudio.PDFium.Win32`, with only `win-x64`: `pdfium-win-x64/bin/pdfium.dll` →
`runtimes/win-x64/native/pdfium.dll`. Add `.Linux` and `.macOS` with app epic 034. Where the package is hosted is
the owner's choice (a local feed folder in the app repository, GitHub Packages or nuget.org); see the app's
`tasks/roadmap.md`, "Patched PDFium".

## Use in the app

- Keep `PDFiumCore` at the version that matches the branch (157.0.8100 for `openpdfstudio/8100`).
- Exclude the stock binaries and reference ours, in `OpenPdfStudio.Core.csproj`:

  ```xml
  <PackageReference Include="bblanchon.PDFium.Win32" Version="157.0.8100" ExcludeAssets="all" />
  <PackageReference Include="OpenPdfStudio.PDFium.Win32" Version="157.0.8100.1" />
  ```

  Two packages that both carry `runtimes/win-x64/native/pdfium.dll` conflict, so the exclusion is required. Check
  that it also holds for the projects that get PDFium through `OpenPdfStudio.Core` (the app and both test projects),
  in `bin` and in the publish output, for example with a test that reads the loaded `pdfium.dll`'s file version.
- Update `THIRD-PARTY-NOTICES.md` and `installer/dependency-inventory.txt`: a modified PDFium, built from this fork.
