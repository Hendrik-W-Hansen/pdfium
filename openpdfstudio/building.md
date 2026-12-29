# Building and packaging the patched PDFium

Written on 2026-12-10. Updated on 2026-12-10 with the local Docker test build. Updated on 2026-12-12 with the
baseline on `chromium/8206`. Updated on 2026-12-12 for app epic 036 ("How the app gets PDFium today"). Updated on
2026-12-16 with the build in this repository, the checks, the release `openpdfstudio/161.0.8206.1` and the package
`OpenPdfStudio.PDFium` (fork epic E2). Updated on 2026-12-29 with the baseline and the build changes for
`chromium/8230` and the release `openpdfstudio/162.0.8230.1`; run numbers, sizes and times below are from the
8206 release unless they say otherwise.

## How the app gets PDFium today

`OpenPdfStudio.Core.csproj` references our package `OpenPdfStudio.PDFium` 161.0.8206.1 (since 2026-12-29, app epic 035),
which is committed in the app's `nuget/` folder. The app calls PDFium through its own bindings (`[LibraryImport]` in
`OpenPdfStudio.Core/Pdfium/Native/`); `PDFiumCore` is gone. NuGet copies `runtimes/win-x64/native/pdfium.dll` into the
build and publish output; the installer and the MSIX take it from there. Two app tests check the binary:
`Every_binding_is_exported` (each binding is exported by the loaded `pdfium.dll`) and
`Loaded_pdfium_is_the_expected_build` (its file version is `161.0.8206.1`, `ExpectedPdfiumVersion` in
`NativeBindingTests`).

## Build in GitHub Actions

The binaries are built, checked, packed and released by this repository's GitHub Actions (fork epic E2, built and
run on 2026-12-16). The repository is public, so the runners are free, and no secret or token is needed.

**The build files** are in `openpdfstudio/build/`. They are the build scripts of
[bblanchon/pdfium-binaries](https://github.com/bblanchon/pdfium-binaries) (MIT), copied from commit
`e70c28b09ea0bd74b72f8a2f846d325e5c2c9982` (2026-12-13) with the same relative paths: `steps/00-environment.sh` to
`09-test.sh`, the build patches for the three targets, `PDFiumConfig.cmake`, `example/`, `.gitattributes`, `.gitignore`
and his `LICENSE`. For `chromium/8230` two of the steps are from a later commit (Rust, below). Two lines are changed,
and `openpdfstudio/build/README.md` says so and how to take in his later changes:

- `steps/02-checkout.sh`, line 3: the URL of PDFium comes from `PDFium_REPO_URL`, which `build.yml` sets to this
  repository, so `gclient` checks out the branch of the run from GitHub (`DEPS` still fetches the dependencies from
  Google);
- `patches/win/resources.rc`: the `FileDescription` of `pdfium.dll` is `PDFium (compiled by
  github.com/Hendrik-W-Hansen/pdfium)` (D3); `CompanyName` and the copyright stay Google's.

The build patches (shared library, public headers, Windows resources) stay patch files that the build applies; they
never become commits in PDFium's code, so the patch commit (`patches.md`) is still the only commit in PDFium's own
files. `enable_v8` is false: no V8 and no XFA, as in the stock package.

**Rust.** From `chromium/8230` on, PDFium only builds with Rust (`enable_rust=true`, set in `steps/05-configure.sh` and
in `test.sh`); `gclient` fetches the toolchain. libpng is gone, and PDFium's PNG reader is a Rust library. Our binaries
hold no Rust code, because only XFA and the test programs use that reader and we build without XFA: none of the three
builds of run 52426292563 has a Rust step, and the inputs of `pdfium` in the Linux configuration have no Rust library
(checked 2026-12-29). So the licences of the Rust libraries (`png`, `flate2` and others) are not needed in the package.
`steps/08-licenses.sh` goes by everything in `build.ninja`, the test programs included, so it still adds
`rust-library.html` (the Rust standard library, 2.6 MB), as it added `libpng.txt` before; we leave the script as it is.
Check this again if XFA is ever turned on or a new release uses Rust in more places: look for `.rlib` in
`ninja -C <build folder> -t inputs pdfium`.

**The workflows** are in `.github/workflows/`:

- `build.yml`: reusable; builds one target (`version`, `target_os`, `target_cpu`) of the branch and commit the run is
  for, and fails unless it built `$GITHUB_SHA`. Runners: `windows-2022`, `ubuntu-24.04`, `macos-15`.
- `build-one.yml`: one target by hand (`version`, `target_os`, `target_cpu`), for trials.
- `check.yml`: the checks of the next section, reusable and by hand (`artifact_run_id`, `targets`, `tc_tw_targets`,
  `stock_tag`, `version`, `stock_only`).
- `build-all.yml`: the whole build, with the inputs `version`, `release` (default false), `targets` (default all
  three; only leaving out `mac-arm64` works end to end) and `skip_mac_tc_tw` (default false). Its jobs: `resolve`,
  the three builds, `check`, `pack` and, with `release` on, `release` (below).

`resolve` runs first and refuses, before anything is built: a run that is not on a branch `openpdfstudio/<build>`; a
version that is not `<major>.0.<build>.<n>` with `n` of 1 or more; a `chromium/<build>` release of
bblanchon/pdfium-binaries that is not named `PDFium <major>.0.<build>.0`; with `release` on, a tag
`openpdfstudio/<version>` that exists already, or targets other than all three.

**A run builds the branch and the commit it was started on.** `gclient` checks out `origin/<branch>` from this
repository; if the branch moves during the run, the builds fail with "moved during the run". The `revinfo.json` in each
archive names the commit.

**How a run is started.** `workflow_dispatch` only offers workflows that are on the GitHub default branch, so the
default branch is the branch being built: `openpdfstudio/8206` from 2026-12-14 (D1), and `openpdfstudio/8230`
since 2026-12-29 (old branches stay on `origin` unchanged). Runs are started with `gh workflow run` and
watched with `gh run watch`; `--log-failed` shows a failure:

```bash
gh workflow run build-one.yml -R Hendrik-W-Hansen/pdfium --ref openpdfstudio/8230 -f version=162.0.8230.1 -f target_os=linux -f target_cpu=x64
gh workflow run build-all.yml -R Hendrik-W-Hansen/pdfium --ref openpdfstudio/8230 -f version=162.0.8230.1 -f release=false
gh workflow run build-all.yml -R Hendrik-W-Hansen/pdfium --ref openpdfstudio/8230 -f version=162.0.8230.1 -f release=true
gh run watch <id> -R Hendrik-W-Hansen/pdfium --exit-status
gh run view <id> -R Hendrik-W-Hansen/pdfium --log-failed
```

The first is a trial build of one target, the second builds, checks and packs without a release (the package is the
run's artifact `nuget-package`), the third also publishes the release. A version that is released already is refused, so
the next one of the same branch ends in `.2`.

**Times measured** on 2026-12-16 and 2026-12-29 (job durations in minutes as in the run records; the runs are
`https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/<id>`):

| Run | Windows x64 | Linux x64 | macOS ARM64 | Whole run |
|---|---|---|---|---|
| "Build one", linux-x64 (run 49788196353) | | 7.1 min | | 7.2 min |
| `build-all.yml` (run 49791515230) | 13.3 min | 6.8 min | 7.0 min | 14.4 min |
| release run (run 49837351335) | 12.8 min | 5.4 min | 5.8 min | 15 min |
| trial of `162.0.8230.1`, 2026-12-29 (run 52426292563) | 7 min 11 s | 6 min 11 s | 3 min 21 s | |
| release of `162.0.8230.1`, 2026-12-29 (run 52549240622) | 10 min 21 s | 4 min 30 s | 4 min 28 s | |
| bblanchon, stock build, 2026-12-09 | 14 min 13 s | 8 min 35 s | 7 min 40 s | |

The builds run in parallel, so the whole run is the Windows build plus the checks (in the release run `Exports`
20 s and Tc/Tw 42 s), `NuGet package` (22 s) and `Release` (15 s).

**The trial build of `162.0.8230.1`** (2026-12-29, `release=false`, commit `fed7e5597`, run
[52426292563](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/52426292563)) passed on all three targets. The
first attempt found no macOS arm64 runner for the Tc/Tw check; a rerun of the failed jobs passed. The artifact
`nuget-package` is 11357758 bytes, and the package has 20 licence files. The release run came next ("Release and
package").

**What was found on the way:**

- The export comparison of `check.yml` looked for `ours/pdfium-linux-x64/lib/libpdfium.so`, but
  `download-artifact` with a pattern puts a single artifact straight into `ours/`; fixed in the check (run
  [49790336505](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49790336505) failed).
- `nuget pack` printed no warning but packed no licence file with the wildcards `pack/licenses/*` and
  `pack/licenses/*.*` on the Windows runner (runs 49794942051 and 49817590350); the nuspec now writes
  `pack\licenses\*.*` with backslashes, and the `pack` job lists the package and fails when a licence file is missing.
  The `pack` job also has an explicit `if:`, because the implicit `success()` skipped it when a build job upstream
  was skipped.
- GitHub-hosted macOS arm64 runners were not available in several runs on 2026-12-16 (jobs cancelled, "not acquired
  by Runner"; runs 49797579394, 49805687306 and 49825840461). This is a capacity problem, not a build fault. The
  release's mac-arm64 check was run later; see "Checks".
- The archive's `include/` holds `fpdfview.h.orig`, left by GNU `patch` because `public_headers.patch` applies with
  offsets on `chromium/8206`. It comes from the unchanged scripts; the package takes no headers and leaves it out.

### Local build (only when needed)

`build.sh` in pdfium-binaries builds one target locally, and PDFium's own `docs/getting-started.md` describes a plain
build. Both need depot_tools, a `gclient sync` of many GB and Clang. On Windows, `DEPOT_TOOLS_WIN_TOOLCHAIN=0` uses
the local Visual Studio install. For patch work use the Docker build below (`## Local test build in Docker`); the unit
tests are the fastest check:
`pdfium_unittests --gtest_filter=CPDFPageContentGeneratorTest.*`.

## Checks

`check.yml` runs in every run of `build-all.yml` after the three builds, and by hand. It compares our binaries with
the stock binaries of bblanchon/pdfium-binaries, release `chromium/<build>` (found by `resolve`).

**The Tc/Tw check** is `openpdfstudio/check/check_tc_tw.c` (with a `CMakeLists.txt`), built against the headers and
the library of each binary. It writes a one-page PDF in memory with two Helvetica text objects, `3 Tc (HelloWorld) Tj`
and `5 Tw (Hello World) Tj`, loads it, changes the fill colour of the first object, calls `FPDFPage_GenerateContent`,
saves to memory, loads the saved copy and compares the width of both objects before and after (within 0.01). Exit
code 0: both widths kept; 1: a width changed (the spacing was lost); 2: the check could not run. It runs on our binary
(must exit 0) and on bblanchon's stock archive (must exit 1), on `windows-2022`, `ubuntu-24.04` and `macos-15`.
Measured in the run of 2026-12-16 ([49791515230](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49791515230)):

| Target | Stock Tc width | Stock Tw width | Ours Tc width | Ours Tw width |
|---|---|---|---|---|
| win-x64 | 83.84 -> 56.84, exit 1 | 65.18 -> 60.18 | 83.84 -> 83.84, exit 0 | 65.18 -> 65.18 |
| mac-arm64 | 83.84 -> 56.84, exit 1 | 65.18 -> 60.18 | 83.84 -> 83.84, exit 0 | 65.18 -> 65.18 |
| linux-x64 | 84.06 -> 57.06, exit 1 | 65.40 -> 60.40 | 84.06 -> 84.06, exit 0 | 65.40 -> 65.40 |

The trial build of `162.0.8230.1` (run 52426292563) gave the same widths and exit codes on all three targets, against
stock `chromium/8230`.

The stock binaries lose 27 pt of the Tc object's width and 5 pt of the Tw object's (at 12 pt), which is what the app
measured; ours keep both.

**The released mac-arm64 binary was checked after the release.** GitHub-hosted macOS arm64 runners were not
available for the `Check / Tc/Tw mac-arm64` job in three runs (49797579394, 49805687306 and 49825840461; the job was
cancelled without a runner). By the owner's ruling of 2026-12-16 the release
`openpdfstudio/161.0.8206.1` was made with `skip_mac_tc_tw=true`: mac-arm64 was built, compared for exports and
packed without its Tc/Tw check, and the release notes say so. The check was then run on its own with `check.yml`
(`artifact_run_id=49837351335`, `targets=mac-arm64`, `tc_tw_targets=mac-arm64`) on the release run's artifact
`pdfium-mac-arm64` (sha256 `ea1e053493a1d26857f1db477e6e1ed4ce7fc6555946d70ea78f4e82eac9fb87`): the first attempt of
run [49881149370](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49881149370) found no runner, and its rerun on
2026-12-17 passed, with the same widths as in the table above (stock exit 1, ours exit 0). A later release runs the
full check (leave `skip_mac_tc_tw` at its default false) when a macOS arm64 runner is available, or the same separate
check afterwards.

**The export comparison** lists the exported functions of our and the stock binary with the llvm tools on `ubuntu-24.04`
and requires the same set per target, with `FPDF_InitLibrary` and `FPDFPage_GenerateContent` present. Counts (run
49791515230): win-x64 471, linux-x64 646, mac-arm64 843, ours and stock the same set. On `chromium/8230` the public
headers have one new function, `FPDF_SetEntropySource`, and none removed or changed; the counts there (run 52426292563)
are win-x64 472, linux-x64 647 and mac-arm64 626, again the same set as stock. The release run's `Exports` job
passed for all three targets.

**The file version** of `pdfium.dll` is read from the Windows build: ours `161.0.8206.1`, stock `161.0.8206.0`.
Opened on a downloaded artifact, it also shows `FileDescription` `PDFium (compiled by
github.com/Hendrik-W-Hansen/pdfium)` and `CompanyName` `Google Inc.`.

**`resolve` refuses a version that does not fit the branch**, before anything is built: version `161.0.8206.0` on
`openpdfstudio/8206` failed in `Resolve` with "the version must be <major>.0.8206.<n> with n >= 1" and every other job
was skipped (run [49794248099](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49794248099)).

**`check.yml` can be started on its own** on another run's artifacts, for example:

```bash
gh workflow run check.yml -R Hendrik-W-Hansen/pdfium --ref openpdfstudio/8230 -f artifact_run_id=<run id> -f targets=linux-x64 -f stock_tag=chromium/8230
```

and with `-f stock_only=true` it checks the stock binaries alone, which shows the Tc/Tw check failing on them (run
[49790652663](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49790652663) did that for win-x64 and
mac-arm64: exit 1 on both).

## Local test build in Docker

For patch work, `openpdfstudio/test.sh` builds `pdfium_unittests` and `pdfium_embeddertests` for Linux in a Docker
container and runs them. The owner allowed this local build for patch work (D1, 2026-12-10); nothing is installed on
the host. The script builds image `pdfium-build-env` (Ubuntu 24.04 with git, python3, curl, `locales` with
`da_DK.UTF-8` for an embedder test, and a few tools), keeps depot_tools, the checkout and the build in the Docker
volume `pdfium-build` (at `/work`) and binds the repository at `/src`. What gets built is the working tree as it is:
the committed state plus uncommitted and untracked changes (a patch of them is applied on a checkout in the volume).
`testing/corpus` is not fetched (`checkout_testing_corpus` is false in `/work/.gclient`); neither binary needs it.
The gn args are `is_debug=false dcheck_always_on=true pdf_is_standalone=true pdf_enable_v8=false pdf_enable_xfa=false
use_remoteexec=false is_component_build=false enable_rust=true`.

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
  to 00:54, 2026-12-12). For 8230 the build and both test runs took 2 minutes, without the sync (2026-12-29).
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

`chromium/8230`: run on 2026-12-29 on commit `efcf7cc73` of `openpdfstudio/8230` (its PDFium files are those of
`upstream/chromium/8230` at `2be387ab2`), with `enable_rust=true` added to `test.sh`: `pdfium_unittests` 1298 tests
passed, `pdfium_embeddertests` 914 tests passed. Failing tests: None. With the patch (`d59dd779e`): 1302 and 914 passed,
none failing; the four more are the patch's own tests. With the patch's tests but Google's generator, 14 unit tests and
2 embedder tests fail, all from the patch commit (`patches.md`, "Tests").

## Release and package

**The newest release** is `openpdfstudio/162.0.8230.1`, "PDFium 162.0.8230.1 (Open PDF Studio)", at
`https://github.com/Hendrik-W-Hansen/pdfium/releases/tag/openpdfstudio/162.0.8230.1`, published
2026-12-29T15:48:42Z by the run
[52549240622](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/52549240622) of `build-all.yml`
(`version=162.0.8230.1`, `release=true`). Its tag is on the commit built, `fd2ffe826` (branch `openpdfstudio/8230`). The
first attempt found no macOS arm64 runner for the Tc/Tw check, so nothing was published; a rerun of the failed jobs
passed. All checks ran: Tc/Tw on all three targets (stock exit 1, ours exit 0) and the same exports as stock (472, 647
and 626). Its assets, downloaded and verified on 2026-12-29:

| Asset | Size in bytes | SHA-256 |
|---|---|---|
| `pdfium-win-x64.tgz` | 4169295 | `ab0873f731bf1edee2f90d316ff6c14a929a3660637f63929328f880cfa3c718` |
| `pdfium-linux-x64.tgz` | 4048322 | `a843d1420fab18a2f5ee35d4a65059c2ecd5ddbff0295c303c53211397ec8ae3` |
| `pdfium-mac-arm64.tgz` | 3756996 | `8b6e8e8643fb7a173f0035c2ad80702382ed11ad9585b4ee6e404f7857bcd797` |
| `OpenPdfStudio.PDFium.162.0.8230.1.nupkg` | 11389012 | `a631f5b721078dc72d2abee80c92f4d6c29742039805faac1116640c822390e7` |
| `SHA256SUMS` | 365 | |

The `pdfium.dll` in it (package and archive) has file version `162.0.8230.1` and SHA-256
`9aab23737a09e7d06f718be849c8499111226da65890616aea8f1839cec1c5b8`. The package is laid out like the one below, with
`rust-library.html` in `licenses/` instead of `libpng.txt`. By the owner's ruling of 2026-12-29 it was released without
being tried in the app first.

**The release before it** is `openpdfstudio/161.0.8206.1`, "PDFium 161.0.8206.1 (Open PDF Studio)", at
`https://github.com/Hendrik-W-Hansen/pdfium/releases/tag/openpdfstudio/161.0.8206.1`, published
2026-12-16T16:02:09Z by the run
[49837351335](https://github.com/Hendrik-W-Hansen/pdfium/actions/runs/49837351335) of `build-all.yml`
(`version=161.0.8206.1`, `release=true` and `skip_mac_tc_tw=true`, 15 min, all jobs green).
Its tag is on the commit built, `fcf9b45c2`
(branch `openpdfstudio/8206`). Its five assets:

| Asset | Size in bytes |
|---|---|
| `pdfium-win-x64.tgz` | 4139692 |
| `pdfium-linux-x64.tgz` | 4048080 |
| `pdfium-mac-arm64.tgz` | 3798344 |
| `OpenPdfStudio.PDFium.161.0.8206.1.nupkg` | 11598030 |
| `SHA256SUMS` | 365 |

The notes of the release name the repository, the branch and the commit built, Google's `chromium/8206` at
`9469fd74d12d2ed03cbbf600962d95cb032bf7b9`, the patch commit `8d22d401f66007b24083f571fccd164cab690c1e` ("Write Tc and
Tw when generating text object content"), the run, and that the Tc/Tw check passed on win-x64 and linux-x64 and failed
on their stock binaries but was not run on mac-arm64 (it passed in a later run; see "Checks"). Releases, their tags and their assets are never
deleted or changed, so the binary of any app version can be found again.

Fetch and verify it:

```bash
gh release download openpdfstudio/161.0.8206.1 -R Hendrik-W-Hansen/pdfium -D <folder>
(cd <folder> && sha256sum -c SHA256SUMS)
```

**The package** of that release is `OpenPdfStudio.PDFium` 161.0.8206.1, packed by the `pack` job of `build-all.yml` from
`openpdfstudio/package/OpenPdfStudio.PDFium.nuspec` (the job fails on any `nuget pack` warning, and on a missing
required entry or licence file). Its layout (29 entries in the run without mac-arm64, 30 in the release):

- `runtimes/win-x64/native/pdfium.dll`, `runtimes/linux-x64/native/libpdfium.so` and
  `runtimes/osx-arm64/native/libpdfium.dylib`;
- `lib/native/_._` and `lib/netstandard2.0/_._`, placeholders so that NuGet accepts a package with native files only;
- `README.md`;
- `licenses/`: 20 files, the union of the `licenses/` folders of the three builds (`pdfium.txt`, `abseil.txt`,
  `agg23.txt`, `brotli.txt`, `dragonbox-Apache2-LLVM.txt`, `dragonbox-Boost.txt`, `fast_float.txt`, `freetype.txt`,
  `harfbuzz.txt`, `highway.txt`, `icu.txt`, `lcms.txt`, `libjpeg_turbo.ijg`, `libjpeg_turbo.md`, `libopenjpeg.txt`,
  `libpng.txt`, `libyuv.txt`, `llvm-libc.txt`, `simdutf.txt`, `zlib.txt`), checked against the builds in every run;
- the licence expression `BSD-3-Clause AND Apache-2.0` and a `repository` element with the URL of this repository, the
  branch and the commit built.

There are no `build/` targets for .NET Framework or C++, no headers and no `.lib`.

The `.tgz` archives also hold `include/`, `lib/pdfium.dll.lib` (Windows), `args.gn`, `revinfo.json`, `VERSION` and
bblanchon's MIT `LICENSE` of the build scripts, which the package leaves out.

**Test restores** (E2.4 and E2.5, a throwaway `net10.0` console with its own packages folder, the user's NuGet cache
untouched): the package of the release puts `runtimes/linux-x64/native/libpdfium.so`,
`runtimes/osx-arm64/native/libpdfium.dylib` and `runtimes/win-x64/native/pdfium.dll` in `bin/Debug/net10.0/runtimes/`,
the `pdfium.dll` there and in the `win-x64` publish output has file version `161.0.8206.1`, and the program loads the
library ("pdfium loaded"). E2.4's restore built with 0 warnings, so the `lib/` placeholders are kept (the epic's
package-layout risk).

## The next build

**A fix on the same branch.** On a branch that gets no cherry-picks from Google (such as `chromium/8230`; see
`updating.md`, "Take in a fix on the same release"), a fix to our patch is a new commit on `openpdfstudio/<build>`,
pushed normally (`git push origin openpdfstudio/<build>`), never an amend, rebase or force push. A branch that does get
cherry-picks is rebased and force-pushed as `updating.md` says; that rewrites the commits of earlier releases, which
their tags keep. Either way every release's archives and package are kept for good and its tag keeps the commit it was
built from, so the binary of any app version can be fetched again; `build-all.yml` builds only the tip of a branch, so
an older release is fetched from its release, not rebuilt. Then run `build-all.yml` without `release` and check its
package, and run it with the next free version (for example `162.0.8230.2`; `resolve` refuses a tag that exists) and
`release=true`; the app then moves to that version. Leave `skip_mac_tc_tw` at false when a macOS arm64 runner is
available, so that the mac-arm64 binary is checked too.

**A new branch.** After `updating.md`, "Move to a new PDFium release": push `openpdfstudio/<build>`, make it the default
branch (`gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/<build>`, D1), compare pdfium-binaries
since the commit recorded in `openpdfstudio/build/README.md` and take in what the three targets need, then build version
`<major>.0.<build>.1`, where `<major>` is the first number of bblanchon's release name for `chromium/<build>` (`gh
release view chromium/<build> -R bblanchon/pdfium-binaries --json name`, for example "PDFium 162.0.8230.0", so our first
version of this branch is `162.0.8230.1`). If bblanchon has no release of that build, `resolve` and the checks cannot
compare: pick a build he released, or ask the owner. If "Apply patches" fails, take in his newer patches first.

Each run's URL, times and results go into the run's notes; a new release replaces nothing, old releases stay.

## Use in the app

The app took the package on 2026-12-29 (app epic 035). For a later version, follow the app's `installer/README.md`: the
`.nupkg` in `nuget/`, the version in `OpenPdfStudio.Core.csproj`, `ExpectedPdfiumVersion`, the licence texts and
`THIRD-PARTY-NOTICES.md`. For 8230 the package's `licenses/` has `rust-library.html` and no longer `libpng.txt`
(see "Build in GitHub Actions", **Rust**).

The hand-over written for app epic 035, kept as a record:

- Get `OpenPdfStudio.PDFium.161.0.8206.1.nupkg` from the release (command above) and verify it with `SHA256SUMS`. It
  goes into the app's local feed folder, named in a new `nuget.config` of the app, and is committed there (epic D3;
  the folder's name is app epic 035's choice).
- In `OpenPdfStudio.Core.csproj`, one `<PackageReference Include="OpenPdfStudio.PDFium" Version="161.0.8206.1" />`
  replaces the three `bblanchon.PDFium.Win32`, `.Linux` and `.macOS` references, with no `ExcludeAssets`: nothing else
  then carries a PDFium binary (epic D1, D4).
- `ExpectedPdfiumVersion` in `NativeBindingTests` (line 11) becomes `"161.0.8206.1"`. `Every_binding_is_exported`
  should pass unchanged, since the export lists equal stock 161.0.8206.0 (471, 646 and 843 functions).
- The licence files: the package's `licenses/` has two files that the app's `licenses/` folder lacks, `brotli.txt` and
  `libyuv.txt` (bblanchon added them after the stock build; compared by file name on 2026-12-16). 035 takes the
  package's licence files. The app's `licenses/pdfium-binaries.txt` (bblanchon's MIT notice, taken in app task 036.12)
  stays: the binary is still built with pdfium-binaries' build scripts, build patches and `resources.rc` (MIT), whose
  text is the `LICENSE` in each release archive, although the package leaves it out.
- The osx-arm64 binary in the package was checked for Tc/Tw after the release, in run 49881149370 (see "Checks"),
  not in the release run itself.
- The rest is app epic 035's: turning on `Character_and_word_spacing_survive_content_rewrites`,
  `THIRD-PARTY-NOTICES.md` (a modified PDFium built from this repository; the licence texts are in the package's
  `licenses/` and in each archive), the installer inventory, and checking `bin` and the publish output of the app and
  both test projects.
