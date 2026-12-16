# Taking in PDFium's changes

PDFium does not merge new work into old release branches. Each release is a branch cut from `main`
(`chromium/8100`, `chromium/8193`, `chromium/8211`, …), so the fork follows PDFium by moving its own commits onto a
newer release branch. Merging `upstream/main` into an `openpdfstudio/*` branch is never done.

Commands are for PowerShell from the repository root (`C:\Projects\pdfium`); they work the same in Git Bash.

## See what is new

`git fetch upstream` fetches every branch of Google's repository (the remote's refspec is
`+refs/heads/*:refs/remotes/upstream/*`), several thousand `chromium/*` branches. To fetch one release branch only:

```powershell
git fetch upstream refs/heads/chromium/8206:refs/remotes/upstream/chromium/8206
```

or everything:

```powershell
git fetch upstream
```

```powershell
git branch -r --list "upstream/chromium/*" --sort=-committerdate | Select-Object -First 5
```

`git log --oneline upstream/chromium/<build>..openpdfstudio/<build>` shows our commits on a branch.
`git ls-remote upstream "refs/heads/chromium/*"` lists the release branches without fetching them.

## Move to a new PDFium release

The binary must come from the release the app is built and tested against: the build number of the app's PDFium
package. Today that is `bblanchon.PDFium.Win32`, `.Linux` and `.macOS` 161.0.8206, which the app references directly
(app epic 036), so `chromium/8206`; once the app uses our own package (fork epic E2, app epic 035), it is the branch
that package is built from. The app's own bindings (`[LibraryImport]` in `OpenPdfStudio.Core/Pdfium/Native/`) follow
the public headers, and `Every_binding_is_exported` checks them against the loaded binary. Move the app to the new
build first, then the fork (for example to `chromium/8215`):

```powershell
git fetch upstream refs/heads/chromium/8215:refs/remotes/upstream/chromium/8215
```

```powershell
git switch -c openpdfstudio/8215 openpdfstudio/8206
```

```powershell
git rebase --onto upstream/chromium/8215 upstream/chromium/8206
```

The rebase replays only our commits (the fork files and the patches) on top of the new release. If it stops on a
conflict, Google changed the same lines: fix the patch so it does the same thing on the new code, `git add` the file,
`git rebase --continue`, and re-run the patch's unit test in the build. Then push the new branch:

```powershell
git push -u origin openpdfstudio/8215
```

Before the move, run `bash openpdfstudio/test.sh` once on the plain new release and record its baseline in
`building.md` (a changed `DEPS` makes the script sync and build from a clean `out/Release`). After it, a moved patch
can also break Google's newer tests that compare the generated output, as on 8206 (the four `GenerateContent*` tests
of `CPDFPageContentGeneratorTest`, see `patches.md`): update their expectations in the patch commit and say so in its
message. Re-measure the numbers the patch commit sets (the saved sizes in `fpdf_save_embeddertest.cpp`) on the new
release.

The move from 8100 to 8206 (fork epic E1) was done in steps instead, because the task run that did it does not
rebase: `openpdfstudio/8206` was made from `upstream/chromium/8206` with `git switch --no-track -c` (without
`--no-track` a branch made from `upstream/...` tracks Google's branch, and a plain `git push` would aim at it), the
fork-file commits were cherry-picked, and the patch was carried over with `git cherry-pick --no-commit` and committed
again. The result is the same.

Keep the old branch. Update `README.md` ("Branches"), `patches.md` (status, line numbers, message), `building.md`
(baseline) and the app's build to the new branch. The fork-file commits carry `.github/` and `openpdfstudio/build/`
along. After pushing the new branch, make it the GitHub default branch with
`gh repo edit Hendrik-W-Hansen/pdfium --default-branch openpdfstudio/<build>` (workflows can only be started from the
default branch), compare pdfium-binaries since the commit recorded in `openpdfstudio/build/README.md`, and build
version `<major>.0.<build>.1` (`building.md`, "The next build").

## Take in a fix on the same release

Google cherry-picks fixes (often security fixes) only into the release branches of Chrome milestones (for example
`chromium/8195`, Chrome 160 stable). A weekly branch that pdfium-binaries builds, such as `chromium/8206`, gets none
after it is cut: there a fix arrives only by moving to a newer release (above). For a branch that does get
cherry-picks:

```powershell
git switch openpdfstudio/<build>
```

```powershell
git rebase upstream/chromium/<build>
```

```powershell
git push --force-with-lease
```

A force push is needed because the rebase rewrites our commits; `--force-with-lease` refuses if someone else pushed
in the meantime. The rebase also rewrites the commits of earlier releases on this branch; their release tags keep the
old commits, so never move or delete a tag, and the binaries of those releases stay in their releases. Rebuild the
binary afterwards with the next version number (`building.md`, "The next build"). On a branch without cherry-picks
(such as `chromium/8206`) a fix to our patch is a new commit instead, never a rebase or force push.

## When a patch is accepted upstream

Once Google merges one of our patches into `main`, the first release branch cut after that has it. When the fork moves
to that release, the rebase finds the change already there and drops our commit (or stops on a conflict that is
solved by skipping it with `git rebase --skip`). Remove the patch from `patches.md` in the same step.

## Offering a patch upstream

Only when the owner asks. It needs Google's contributor licence agreement, signed by the owner, and depot_tools on
the `PATH`:

```powershell
git switch -c upstream-tc-tw upstream/main
```

```powershell
git cherry-pick <commit of the patch>
```

```powershell
git cl upload
```

The review is at `https://pdfium-review.googlesource.com`; `codereview.settings` in the repository root configures
`git cl`. The branch `upstream-tc-tw` is local only and is never pushed to `origin`.
