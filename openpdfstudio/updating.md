# Taking in PDFium's changes

PDFium does not merge new work into old release branches. Each release is a branch cut from `main`
(`chromium/8100`, `chromium/8193`, `chromium/8211`, …), so the fork follows PDFium by moving its own commits onto a
newer release branch. Merging `upstream/main` into an `openpdfstudio/*` branch is never done.

Commands are for PowerShell from the repository root (`C:\Projects\pdfium`); they work the same in Git Bash.

## See what is new

```powershell
git fetch upstream
```

```powershell
git branch -r --list "upstream/chromium/*" --sort=-committerdate | Select-Object -First 5
```

`git log --oneline upstream/chromium/<build>..openpdfstudio/<build>` shows our commits on a branch.

## Move to a new PDFium release

The app's `PDFiumCore` bindings are generated from one release, so the binary and the bindings must come from the
same `chromium/<build>`. Pick the build of the `PDFiumCore` version the app moves to (for example `PDFiumCore`
160.0.8193 is `chromium/8193`), then:

```powershell
git switch -c openpdfstudio/8193 openpdfstudio/8100
```

```powershell
git rebase --onto upstream/chromium/8193 upstream/chromium/8100
```

The rebase replays only our commits (the fork files and the patches) on top of the new release. If it stops on a
conflict, Google changed the same lines: fix the patch so it does the same thing on the new code, `git add` the file,
`git rebase --continue`, and re-run the patch's unit test in the build. Then push the new branch:

```powershell
git push -u origin openpdfstudio/8193
```

Keep the old branch. Update `README.md` ("Branches") and the app's build to the new branch.

## Take in a fix on the same release

Google sometimes cherry-picks a fix (often a security fix) into a release branch after it is cut:

```powershell
git switch openpdfstudio/8100
```

```powershell
git rebase upstream/chromium/8100
```

```powershell
git push --force-with-lease
```

A force push is needed because the rebase rewrites our commits; `--force-with-lease` refuses if someone else pushed
in the meantime. Rebuild the binary afterwards.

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
