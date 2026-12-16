# Epic E2: build the patched PDFium and package it for NuGet

**Status: brief, ready for planning** (written 2026-12-11, rewritten 2026-12-14 for a build in this fork, D5).
Depends on E1 (`openpdfstudio/8206` pushed). Next: plan it into tasks `E2.*` in this folder. When it is done, the
app's epic 035 takes the package in.

## Read first

- `CLAUDE.md` and `openpdfstudio/building.md` ("Build", "Package", "Use in the app": written on 2026-12-10, before app
  epic 036; this epic rewrites them).
- E1 (`E1-move-patch-to-8206.md`) for the branch.
- In the app (`C:\Projects\open-pdf-studio`): `tasks/roadmap.md`, "Patched PDFium" ("Fork and build", "Package and use
  in the app", "Checks"), and `OpenPdfStudio.Core/OpenPdfStudio.Core.csproj`.
- [bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (MIT; its nuspecs say Apache-2.0),
  default branch `master`. It builds the binaries the app ships today. We take the parts we need from it (D5); we do
  not fork it.

## Why

The patch only helps once the app loads a binary built from it. Nothing builds one yet. `building.md` describes a plan,
and so far only the Linux test binaries have been built, locally in Docker, which is not something the app can ship.
The app gets PDFium from NuGet (`bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206). So the patched PDFium has
to be built for each platform the app builds for, packed as a NuGet package and released somewhere the app's restore
can read it. That last part is the app's job (D3).

## Intention

A GitHub Actions workflow in this repository (`Hendrik-W-Hansen/pdfium`) builds `openpdfstudio/8206` for `win-x64`,
`linux-x64` and `mac-arm64` with build scripts taken from pdfium-binaries, and packs one NuGet package
`OpenPdfStudio.PDFium` version `161.0.8206.1` that has the three native libraries under `runtimes/`. A check in that
run shows the binary writes `Tc`/`Tw`. A GitHub release of this repository holds the package and the build archives
(with their licence files). `building.md` says how to repeat all of this for the next build or branch.

## The state today (checked 2026-12-14)

- **This repository** is public (so macOS runners are free) and is not a GitHub fork. Its default branch is
  `openpdfstudio/8100`, which is never pushed again. `openpdfstudio/8206` is pushed and equal to `origin` (E1). Google's
  tree has no `.github/` folder. The fork files today are `CLAUDE.md` and `openpdfstudio/`.
- **There is no fork of pdfium-binaries** and none is wanted (D5).
- **How pdfium-binaries builds** (read on 2026-12-11; parts were read on 2026-12-09 for the app's roadmap):
  - `steps/02-checkout.sh` sets `PDFium_URL='https://pdfium.googlesource.com/pdfium.git'`, runs
    `gclient config --unmanaged "$PDFium_URL"` (with `checkout_configuration=minimal` when V8 is off) and
    `gclient sync -r "origin/${PDFium_BRANCH:-main}" --no-history --shallow`. The solution is named after the URL's
    last part, so `https://github.com/Hendrik-W-Hansen/pdfium.git` still gives a `pdfium` directory. `DEPS` still
    fetches the dependencies from Google.
  - `steps/` runs `00-environment.sh` … `10-pack.sh` in order. `03-patch.sh` applies pdfium-binaries' own build
    patches (`patches/shared_library.patch`, `public_headers.patch`, `clang_rt.patch`, `win/build.patch`,
    `win/resources.rc`, `mac/`, `linux/`, …). They applied to stock 8206, so they should apply to ours, since our patch
    touches none of their files. `09-test.sh` builds the C `example/` against the staged library and runs it where the
    host can. `10-pack.sh` writes `pdfium-<os>-<cpu>.tgz` from `staging/`. `08-licenses.sh` collects the licence files
    (the app's `licenses/` folder was taken from the win-x64 archive in 036.12).
  - Workflows: `build-one.yml` (one target, by hand), `build.yml` (reusable, `workflow_call`), `build-all.yml` (every
    target, then a `nuget` job on `windows-latest` that runs `nuget pack` with `version`, `branch`, `commit` and
    `releaseNotes` properties), `mac-univ.yml`, `patch.yml` and `trigger.yml` (the weekly "Build all").
  - Nuspecs: `bblanchon.PDFium.Win32` (`runtimes/win-x64/native/pdfium.dll`, plus `build/` targets for .NET Framework
    and C++), `.Linux` (`runtimes/linux-x64/native/libpdfium.so`), `.macOS` (`runtimes/osx-arm64/native/libpdfium.dylib`),
    each with the placeholders `lib/native/_._` and `lib/netstandard2.0/_._`.
- **Versions.** The Windows build stamps the workflow's `version` into `pdfium.dll` (`patches/win/resources.rc`). The
  app's `Loaded_pdfium_is_the_expected_build` reads that file version (`161.0.8206.0` today).
- **The app** (after epic 036) references `bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206 in
  `OpenPdfStudio.Core.csproj` and has no `nuget.config`. It builds `win-x64` and, in CI, `linux-x64` and `osx-arm64`.

## Decisions (owner)

- **D1. All three platforms now** (2026-12-11): `win-x64`, `linux-x64` and `mac-arm64` (NuGet RID `osx-arm64`), so
  every platform the app builds gets the patched binary and the stock packages can go. No `win-x86`, `arm64` Windows,
  musl, Android, iOS or WASM. `enable_v8` stays false (no V8, no XFA, as today).
- **D2. Built from `openpdfstudio/8206`** (E1), version `161.0.8206.1` (2026-12-11). The last number counts our builds
  of that branch: `.2` is a rebuild after a fix to `openpdfstudio/8206`, and a new branch starts again at `.1`.
- **D3. The package goes to a local feed in the app repository** (2026-12-11): a folder named in the app's
  `nuget.config`, the `.nupkg` committed. No account, token or secret, locally or in the app's CI. This epic stops at a
  verified package released on GitHub. Adding it to the app's feed and changing the app is app epic 035.
- **D4. One package, `OpenPdfStudio.PDFium`** (2026-12-12), with `runtimes/win-x64/native/pdfium.dll`,
  `runtimes/linux-x64/native/libpdfium.so` and `runtimes/osx-arm64/native/libpdfium.dylib`, README and licences: one
  file per version in the app's feed and one reference in the csproj.
- **D5. The build lives in this repository, not in a fork of pdfium-binaries** (2026-12-14). There is one owner, so a
  second repository only adds a clone, branches and a way to pass our URL into bblanchon's workflows. We copy the
  pdfium-binaries files we need, for our three targets only, as fork files, and record the pdfium-binaries commit they
  came from. Changes in pdfium-binaries are taken by hand when we move to a new PDFium branch (compare their `steps/`
  and `patches/` since the recorded commit). The build patches stay patch files applied at build time; they never
  become commits in PDFium's code, so the one-commit-per-patch rule still holds.
- **Archives are kept for good** (2026-12-12): every release keeps its `.tgz` archives and its `.nupkg`.
- **The `Tc`/`Tw` check writes its own PDF** (2026-12-12): the C check builds a small one-page PDF in memory
  (Helvetica, `3 Tc (HelloWorld) Tj` and `5 Tw (Hello World) Tj`). No file to keep and no download.
- **The `/implement-tasks` run starts and watches the workflow runs itself with `gh`** (2026-12-12): `gh workflow run`,
  `gh run watch --exit-status`, `gh run view --log-failed`, and records run URLs and times.

## Approach (for the planner to turn into tasks)

1. **The build files, as fork files.** From pdfium-binaries' `master`, copy what the three targets need: the `steps/`
   scripts, the build patches for Windows, Linux and macOS and the common ones, `example/`, and the parts of `build.yml`
   and `build-one.yml` the three targets use, with MIT notice and the source commit recorded. Leave out Android, iOS,
   WASM, musl, V8, other CPUs, `mac-univ.yml`, `patch.yml`, `trigger.yml` and bblanchon's nuspecs. Put them under
   `openpdfstudio/` (for example `openpdfstudio/build/`) and the workflows under `.github/workflows/`, and point the
   checkout at this repository and the commit the workflow runs from, instead of Google's URL. Keep the copied scripts
   as close to bblanchon's as possible, so their later changes can be compared. `CLAUDE.md` and `README.md` name the new
   fork files (`.github/` as well as `openpdfstudio/`).
2. **How a run is started.** `workflow_dispatch` only offers a workflow that is on the default branch, which is
   `openpdfstudio/8100` today and is never pushed. The planner raises how to start runs (see the questions).
3. **Check the binary keeps `Tc`/`Tw`, in the run.** A small C check next to `example/` (or a second target in it)
   that builds its PDF in memory, changes one text object (for example its fill colour), calls
   `FPDFPage_GenerateContent`, saves to memory, reloads, and fails unless the saved content keeps the spacing. It runs
   on all three runners. A stock 8206 build fails it, which is shown once. Also compare each library's export list with
   stock `bblanchon.PDFium.*` 161.0.8206.0. It must be the same set, since the patch adds no function.
4. **Package and release.** Our nuspec (D4) with the three native files, the `lib/` placeholders unless a test restore
   shows they are not needed, `README`, licence expression and `repository` element pointing at this repository, with
   no `build/` targets for .NET Framework, Mono or C++. The workflow attaches the three `pdfium-<os>-<cpu>.tgz`
   archives (with licences and headers) and the `.nupkg` to a GitHub release of this repository, tagged for example
   `openpdfstudio/161.0.8206.1`, with the PDFium branch, the commit built and the patch commit in the notes.
5. **Record** in `building.md` (fork-file commit): the build files and where they came from, the workflow and its
   inputs, how long a run takes per target, the release, the package's id, version and layout, the checks, and how to
   make the next build (`.2`), move to a new branch (carrying the build files along, as `updating.md` does for
   `openpdfstudio/`) and take in pdfium-binaries' changes. Rewrite "Use in the app" as a short hand-over to app epic
   035: what it references, the version `Loaded_pdfium_is_the_expected_build` must expect (`161.0.8206.1`), and that
   the three `bblanchon.PDFium.*` references go without any exclusion.

## Risks (check first)

- **Checking out from GitHub instead of Googlesource.** `gclient` against this repository at the run's commit, with
  `DEPS` still from Google, has not been tried. Try it first with a one-target workflow for `linux-x64`, the cheapest
  target, before the three-target workflow.
- **First build here.** A full PDFium build per target on a GitHub runner takes a long time (record it), and the free
  runners' disk can run out. pdfium-binaries builds this way every week, so it works, but the first run here proves it
  for our branch and our copy of the scripts.
- **Package layout.** A package with only `runtimes/<rid>/native/` and no `lib/` placeholder may warn (NU5127, NU5128)
  or restore oddly. Copy the placeholders bblanchon uses unless a test restore shows they are not needed.

## Scope (definition of done)

- [ ] The build files are fork files in this repository, for the three targets only, with the pdfium-binaries commit
      they came from recorded; the patch commit is still the only commit that touches PDFium's own files.
- [ ] A one-target `linux-x64` run from `openpdfstudio/8206` came first and passed.
- [ ] One run of our workflow on `openpdfstudio/8206` with version `161.0.8206.1` built `win-x64`, `linux-x64` and
      `mac-arm64`. The `Tc`/`Tw` check passed on all three, stock 8206 failed it, and the export lists match stock
      161.0.8206.0.
- [ ] `pdfium.dll` has file version `161.0.8206.1`.
- [ ] A GitHub release of this repository holds the three archives and the package `OpenPdfStudio.PDFium`
      `161.0.8206.1`, with `runtimes/win-x64/native/pdfium.dll`, `runtimes/linux-x64/native/libpdfium.so` and
      `runtimes/osx-arm64/native/libpdfium.dylib`.
- [ ] A test restore of the package in a throwaway .NET project (not the app) puts the right native library in `bin`
      on Windows.
- [ ] `building.md` records the build, the times, the release, the checks and the steps for the next build, and hands
      over to app epic 035. `CLAUDE.md`, `README.md` and `updating.md` agree with it.

## Out of scope

- Moving the patch: E1.
- The app: the feed folder, `nuget.config`, the package reference, `ExpectedPdfiumVersion`, turning on
  `Character_and_word_spacing_survive_content_rewrites`, `THIRD-PARTY-NOTICES.md` and the installer inventory are app
  epic 035.
- Publishing to nuget.org or GitHub Packages (D3), signing the binaries, and platforms beyond D1.
- Scheduled builds. A build is started by hand for each new branch or fix.
- A fork of pdfium-binaries (D5).

## Questions for the owner (raise during planning)

- How runs are started, given that `workflow_dispatch` needs the workflow on the default branch: make
  `openpdfstudio/8206` the default branch, start runs by pushing a tag, or another way.
- How the `/implement-tasks` run gets workflow changes onto GitHub before a run can use them (the worker pushes
  `openpdfstudio/8206` before review, or another way), and what that means for one commit per task.
