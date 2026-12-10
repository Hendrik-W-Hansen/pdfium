---
id: 2
title: Write Tc and Tw for text objects, reset text state per stream
epic: openpdfstudio/patches.md (section 1)
depends_on: [1]
status: done
---

# 2 Write Tc and Tw for text objects, reset text state per stream

## Goal

The patch the fork exists for. When PDFium regenerates a page's content stream, `CPDF_PageContentGenerator` drops
every text object's character spacing (`Tc`) and word spacing (`Tw`), so the text shifts after any edit on that
stream. After this task the generator writes both operators when they are non-zero, and every stream it regenerates
or adds starts by resetting `Tc`, `Tw`, `Tz` and `Ts`, so text in it is not laid out with values left over from
earlier, untouched streams. The change is one commit in PDFium's own style with unit tests, so it can be carried to
new releases and offered upstream as it is; the app (epic 035) then ships a binary built from it.

## Context

- **Generator:** `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp` (line numbers for this branch before the change).
  - `ProcessText` (:944-1018) writes, in this order: `ProcessGraphics` (`q ` plus colours, line width, clip, `gs`),
    `BT `, `<matrix> Tm ` only if the text matrix is not the identity (:949-952), the font resource lookup (:954-996),
    `/<name> <size> Tf ` (:998-999), `<mode> Tr ` (:1000, always written), the `[...] TJ` array (:1002-1016), `ET` and
    `EndProcessGraphics` (` Q\n`). The comment block above it (:939-943) lists the operators it writes, one line each
    (`// Tm sets ...`, `// Tf sets ...`, `// Tr sets the text rendering mode.`, `// TJ sets ...`).
  - `ProcessDefaultGraphics` (:908-915) has no comment above it and writes exactly `0 0 0 RG 0 0 0 rg 1 w 0 J 0 j\n`
    (the `0 J`/`0 j` come from `static_cast<int>(CFX_GraphStateData::LineCap::kButt)` / `LineJoin::kMiter`) and then
    `/<default gs name> gs `. Its only caller is `GenerateModifiedStreams` (:378), which starts every regenerated or new
    stream with `q\n`, an inverse `cm` if needed, `ProcessDefaultGraphics`, then the objects, then `Q\n`. On a fresh
    page the default ExtGState is named `FXE1` (`RealizeResource` names resources `FX<first letter of type><n>`).
  - `ProcessPageObjects` (forms, annotation appearance streams, tests) does not call `ProcessDefaultGraphics` and is
    not changed.
  - Numbers are written with `WriteFloat` (`core/fxcrt/stream_write_utils.h`): `3` → `3`, `0.5` → `.5`,
    `-1.25` → `-1.25`, `15.5` → `15.5`. `WriteMatrix` writes `a b c d e f` the same way.
  - Header `core/fpdfapi/edit/cpdf_pagecontentgenerator.h`: `ProcessText` and `ProcessDefaultGraphics` are private;
    `friend class CPDFPageContentGeneratorTest;` gives the test fixture access. The header is **not** changed.
- **Text state:** `core/fpdfapi/page/cpdf_textstate.h:52-56`: `GetCharSpace()/SetCharSpace(float)`,
  `GetWordSpace()/SetWordSpace(float)`, default 0. The parser stores `Tc`/`Tw` operands unchanged. `Tz` is folded
  into the object's text matrix (`OnChangeTextMatrix`, `cpdf_streamcontentparser.cpp:1458-1470`: `[Th 0 0 1 0 0] x Tm
  x CTM`), and `Ts` into its position (`CPDF_AllStates::GetTransformedTextPosition`: `Tm` applied to
  `(x, y + rise)`). So the `Tm` that `ProcessText` writes already contains `Tz` and `Ts`; if an earlier stream leaves
  `Tz` or `Ts` set, they are applied a second time. That is why the stream-start reset covers all four. Text state
  operators are allowed at page level outside `BT ... ET`.
- A content stream with `/F1 12 Tf` and no font resource parses with the stock `Helvetica` (`FindFont` falls back to
  `CFX_Font::kDefaultAnsiFontName`), which the tests below rely on. Hex of `Hello World`: `48656C6C6F20576F726C64`.
- **Unit tests:** `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp` (already in `pdfium_unittests`; new
  `TEST_F`s need no BUILD change).
  - Fixture `CPDFPageContentGeneratorTest : TestWithPageModule` (:31-53) with helpers `TestProcessPath`,
    `TestGetResource`, `TestProcessText`, each calling the private method.
  - `ProcessStandardText` (:274-339) shows how to make a text object: `std::make_unique<CPDF_TextObject>()`,
    `mutable_text_state().SetFont(CPDF_Font::GetStockFont(doc.get(), "Times-Roman"))`, `SetFontSize(10.0f)`,
    `Transform(CFX_Matrix(1, 0, 0, 1, 100, 100))`, then `SetText("Hello World")` (font first: `Transform` computes
    glyph positions). Its expected strings `" gs BT 1 0 0 1 100 100 Tm /"` and
    `" 10 Tf 0 Tr [<48656C6C6F20576F726C64>] TJ ET Q\n"`, and those of `ProcessText` (:341-417,
    `" 15.5 Tf 4 Tr [<4920616D20696E646972656374>] TJ ET Q\n"`), must pass **unchanged**: they are the check that
    text without spacing gives the same output as before. Do not edit these two tests.
  - `ProcessFormWithPath` (:438-461) shows how to parse a content stream into a form: `static constexpr uint8_t
    kContents[] = "..."`, `pdfium::MakeRetain<CPDF_Stream>(DataVector<uint8_t>(std::begin(kContents),
    std::end(kContents)), pdfium::MakeRetain<CPDF_Dictionary>())`, `std::make_unique<CPDF_Form>(doc.get(), nullptr,
    stream)`, `ParseContent()`, then `CPDF_PageContentGenerator generator(form.get())` and
    `generator.ProcessPageObjects(&buf)`.
  - `ProcessContentMarksWithProperties` (:463-487) shows a page: `doc->CreateNewPage(0)` (a page dict with only
    `/Type`), `pdfium::MakeRetain<CPDF_Page>(doc.get(), page_dict)`, `AppendPageObject(std::move(obj))`.
  - Useful API: `CPDF_Page::ParseContent()`, `GetPageObjectCount()`, `GetPageObjectByIndex(i)`, `AsText()`,
    `text_state()`, `GetTextMatrix()` (a `CFX_Matrix` with `a b c d e f`), `GetRect()` (a `CFX_FloatRect`),
    `CPDF_PageContentGenerator::GenerateContent()` (public). The generator copies the holder's object list in its
    constructor, so append objects **before** constructing it. `GenerateContent()` writes a new object (one with no
    stream yet, the default for `CPDF_TextObject()`) into a new stream appended to `/Contents`, turning a single
    `/Contents` stream into an array (`CPDF_PageContentManager::AddStream`), and creates `/Resources` itself.
    `CPDF_Dictionary::GetArrayFor("Contents")` resolves the reference. `ByteString::Contains`, `First`, `Last`,
    `unsigned_span()` exist.
- **Build and test:** task 1 added `openpdfstudio/test.sh` (run from Git Bash in the repository root):
  `bash openpdfstudio/test.sh [gtest-filter]` builds `pdfium_unittests` and `pdfium_embeddertests` from the working
  tree (`HEAD` plus all uncommitted and untracked changes) in Docker and runs them, printing a summary and, as its last
  line on every exit path, `test.sh: done, exit <code>`. `bash openpdfstudio/test.sh --format <file>...` runs
  clang-format in the container on the lines of those host files that differ from `HEAD` (so Google's other lines are
  not touched); it calls `git-clang-format --force`, so it works on files with unstaged changes and leaves them
  unstaged. `openpdfstudio/building.md`, section "Local test build in Docker", has the measured times and, under
  `### Baseline`, the tests that already fail on the unpatched branch.
- **How to wait for a long run.** A full run can take longer than the Bash tool's 10-minute foreground limit, and
  foreground `sleep` is blocked. Never end your turn or write your summary while a run is still going:
  1. Start the run with the Bash tool and `run_in_background: true`, with all output in a log in your scratchpad
     directory, for example `bash openpdfstudio/test.sh > <scratchpad>/test-full.log 2>&1`.
  2. Load the `Monitor` tool (ToolSearch with query `select:Monitor`) and start it with `timeout_ms: 1800000` and the
     command `until grep -q '^test.sh: done' <log>; do sleep 30; done; tail -n 60 <log>`. When it ends, read the
     result. If it expires before the line appears, start it again (check with `tail -n 5 <log>` that the run is still
     making progress). If the `Monitor` tool is not available, start the same until-loop with the Bash tool and
     `run_in_background: true` instead and wait for its completion notice.
  3. Read the log's summary only after the line `test.sh: done, exit <code>` has appeared.
  The filtered runs (`'CPDFPageContentGeneratorTest.*'`) and the format mode are short: run them in the foreground
  with the Bash tool's `timeout: 600000`; if one times out, use the procedure above.
- **How the run commits this task.**
  - **D5 (owner):** May task 2's worker make and amend the patch commit itself, against the task-worker rule "Do not
    commit, stage, stash, switch branches or rewrite git history"? → Yes, for this run only: in implement and fix mode,
    task 2's worker may stage the two PDFium files by name, make the patch commit, amend it while
    `git branch -r --contains HEAD` is empty, and use `git checkout HEAD~1 -- <file>` / `git checkout HEAD -- <file>`
    for the revert check. The task file says that it overrides the general rule for these steps.
  - Steps 10 and 11 (and the amend in a fix round or in step 12) are those steps. **For these steps this task file
    overrides the worker rule "Do not commit, stage, stash, switch branches or rewrite git history", by D5.** Your
    agent definition says "Do not commit, stage, stash, switch branches or rewrite git history. Leave your changes
    uncommitted in the working tree."; in this task, in implement and fix mode, D5 takes precedence for exactly what it
    lists. The rest of that rule still applies: never stash, never switch branches, never stage anything but the two
    PDFium files, never use `git add -A` or `git commit -a`, never push.
  - Why: the tasks are run by `/implement-tasks`, which normally commits a task's whole working tree with `git add -A`
    and the recorder's message. That must not happen to the patch: it would mix fork files into it. So in this task
    (the bullets below):
  - **You (the worker) make the patch commit yourself** (step 10, D5), staging the PDFium files **by name**, never with
    `git add -A` or `git commit -a`, with the PDFium message of step 10. The task file, `owner-notes.md` and every other
    file under `openpdfstudio/` stay uncommitted.
  - **In a fix round or a resumed run** (`git log -1 --format=%s` already prints
    `Write Tc and Tw when generating text object content`): make the fix in the working tree, then fold it into the
    patch commit with `git commit --amend` (step 10's amend form, D5), again staging by name, so the patch stays one
    commit. Amending is allowed because the commit is local: check first that `git branch -r --contains HEAD` prints
    nothing. If it prints a branch, stop and report `STATUS: blocked` with the reason in the notes file.
  - **For the reviewer:** the change to review is the patch commit (`git show HEAD`, subject
    `Write Tc and Tw when generating text object content`) plus the uncommitted working tree (`git status --short`,
    `git diff`), which must contain nothing outside `openpdfstudio/`.
  - After the review, the run records this task file and makes its own commit with `git add -A`. That commit then
    holds only fork files (the recorded task file, the notes file), a separate fork-file commit as D3 allows. The run
    then pushes `openpdfstudio/8100` to `origin` (D4). You do not push.
  - **For the recorder:** return the commit message "Record task 2 of the Tc/Tw plan in the fork notes" for that
    fork-file commit. It must not reuse the patch's subject `Write Tc and Tw when generating text object content` or
    this task's title, so the patch commit stays the only commit with that subject. Name the patch commit (short hash
    from `git log -1 --format='%h %s' -- core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp`, and its subject) in the
    recorded task file and as a `[note] Patch commit: <short hash> <subject>` line in this task's section of the notes
    file, because the Progress table there will show the hash of the fork-file commit.
  - **Safety net for the task owner.** Task 2's section of the notes file has, from the start of the run, the line
    `- [note] Before step 6 (commit): if git status --short lists any file outside openpdfstudio/, do not commit; report
    STATUS: blocked.` If the patch commit was not made (the PDFium files are still uncommitted), the run stops there
    before anything is pushed. Leave that line as it is.
- **D2 (owner):** Should regenerated content also reset Tc and Tw to 0 at the start of each stream it writes? → Reset
  at stream start, and reset Tz and Ts there as well: add "0 Tc 0 Tw 100 Tz 0 Ts" to ProcessDefaultGraphics, with a
  test that each of the four is reset (untouched content leaving 3 Tc, 5 Tw, 150 Tz and 4 Ts, followed by a rewritten
  or new stream with text). Text objects still get `Tc`/`Tw` written in ProcessText when non-zero, as patches.md
  describes.
- **D3 (owner):** fork-file commits stay apart from the patch commit, so the patch can be cherry-picked or uploaded
  alone.
- **D4 (owner):** the `/implement-tasks` run may push `openpdfstudio/8100` to `origin` after each task; `upstream` is
  never pushed.
- **`CLAUDE.md` rules for a patch:** one commit; touches only PDFium's own files; says nothing about Open PDF Studio in
  code, comments or message; Chromium C++ style and `.clang-format`; a unit test in PDFium's own test file; message in
  PDFium's form (one-line summary, blank line, the why); no new public function; do not reformat, rename or refactor
  Google's code around the change; never push to `upstream`.

## Plan

1. `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp`, `ProcessText`: directly after the `Tr` line (:1000) and before
   `*buf << "[";`, insert exactly:

   ```cpp
     const float char_space = pTextObj->text_state().GetCharSpace();
     if (char_space != 0) {
       WriteFloat(*buf, char_space) << " Tc ";
     }
     const float word_space = pTextObj->text_state().GetWordSpace();
     if (word_space != 0) {
       WriteFloat(*buf, word_space) << " Tw ";
     }
   ```

   In the comment block above `ProcessText`, after `// Tr sets the text rendering mode.`, add the two lines
   `// Tc sets the character spacing.` and `// Tw sets the word spacing.`

2. Same file, `ProcessDefaultGraphics`: change the first statement so it ends with the text state reset:

   ```cpp
     *buf << "0 0 0 RG 0 0 0 rg 1 w "
          << static_cast<int>(CFX_GraphStateData::LineCap::kButt) << " J "
          << static_cast<int>(CFX_GraphStateData::LineJoin::kMiter) << " j "
          << "0 Tc 0 Tw 100 Tz 0 Ts\n";
   ```

   Leave the two following lines (`default_graphics_name_ = ...` and the `gs` line) as they are. Directly above the
   function (it has no comment today) add:

   ```cpp
   // Writes the default graphics state at the start of a regenerated stream.
   // Also resets the character spacing, word spacing, horizontal scaling and
   // text rise, because an earlier content stream may have left them set, and
   // the text matrix written by ProcessText() already includes the horizontal
   // scaling and the text rise.
   ```

   The function then writes `0 0 0 RG 0 0 0 rg 1 w 0 J 0 j 0 Tc 0 Tw 100 Tz 0 Ts\n/<name> gs `.

3. `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`: add to the fixture, after `TestProcessText`:

   ```cpp
     void TestProcessDefaultGraphics(CPDF_PageContentGenerator* pGen,
                                     fxcrt::ostringstream* buf) {
       pGen->ProcessDefaultGraphics(buf);
     }
   ```

   Add `#include "core/fpdfapi/parser/cpdf_array.h"` in sorted order among the includes (used by step 7).

4. New test `TEST_F(CPDFPageContentGeneratorTest, ProcessTextWithCharAndWordSpace)`, placed after the existing
   `ProcessText` test. Page from `doc->CreateNewPage(0)` as in `ProcessStandardText`; one generator and one buffer
   (`buf.str("")` between objects). Three text objects, each with stock `Helvetica`, `SetFontSize(12.0f)`,
   `Transform(CFX_Matrix(2, 0, 0, 2, 100, 100))`, `SetText("Hello World")`, no colours:
   - `SetCharSpace(3.0f)` and `SetWordSpace(-1.25f)`: the output (`ByteString(buf)`) contains
     `"BT 2 0 0 2 100 100 Tm /"` and ends with
     `" 12 Tf 0 Tr 3 Tc -1.25 Tw [<48656C6C6F20576F726C64>] TJ ET Q\n"` (compare with `Last(...)`).
   - only `SetCharSpace(0.5f)`: ends with `" 12 Tf 0 Tr .5 Tc [<48656C6C6F20576F726C64>] TJ ET Q\n"` and does not
     contain `" Tw "`.
   - only `SetWordSpace(2.0f)`: ends with `" 12 Tf 0 Tr 2 Tw [<48656C6C6F20576F726C64>] TJ ET Q\n"` and does not
     contain `" Tc "`.

5. New test `ProcessDefaultGraphicsResetsTextState`: page from `doc->CreateNewPage(0)`, generator, buffer,
   `TestProcessDefaultGraphics(&generator, &buf)`; `EXPECT_EQ("0 0 0 RG 0 0 0 rg 1 w 0 J 0 j 0 Tc 0 Tw 100 Tz 0 Ts\n/FXE1 gs ",
   ByteString(buf))`. This covers the "rewritten stream" case of D2: every regenerated stream starts with this
   function.

6. New test `TextStateRoundTrip` (units check with `Tz` and `Ts` folded into `Tm`, and no leak between objects in one
   stream):
   - Parse into a `CPDF_Form` (pattern of `ProcessFormWithPath`) the content
     `BT 150 Tz 2 0 0 2 10 20 Tm 4 Ts /F1 12 Tf 3 Tc 5 Tw (Hello World) Tj ET `
     `BT 100 Tz 0 Ts 0 Tc 0 Tw 1 0 0 1 10 60 Tm /F1 12 Tf (Hello World) Tj ET` (one string literal; two text
     objects).
   - `ASSERT_EQ(2u, form->GetPageObjectCount())`; `ProcessPageObjects(&buf)` must return true. The output `out`
     (`ByteString(buf)`) contains `"BT 3 0 0 2 10 28 Tm /"` (a = 1.5 x 2, f = 20 + 4 x 2),
     `" 12 Tf 0 Tr 3 Tc 5 Tw [<48656C6C6F20576F726C64>] TJ ET Q\n"`, `"BT 1 0 0 1 10 60 Tm /"` and
     `" 12 Tf 0 Tr [<48656C6C6F20576F726C64>] TJ ET Q\n"`.
   - Parse the output into a second `CPDF_Form`. Take the span once and build the stream data from it:

     ```cpp
     pdfium::span<const uint8_t> out_span = out.unsigned_span();
     ```

     then `DataVector<uint8_t>(out_span.begin(), out_span.end())` with a new empty `CPDF_Dictionary` (the font name is
     not found there, so it falls back to `Helvetica` again). It has 2 objects. Object 0: char space 3, word space 5,
     and `GetRect()` equal to the first form's object 0 (`EXPECT_FLOAT_EQ` on `left`, `bottom`, `right`, `top`).
     Object 1: char space 0, word space 0, and `GetRect()` equal to the first form's object 1.

7. New test `NewStreamDoesNotInheritTextState` (the D2 test):
   - `doc->CreateNewPage(0)`; set its `/Contents` to a reference (`SetNewFor<CPDF_Reference>("Contents", doc.get(),
     stream->GetObjNum())`) to `doc->NewIndirect<CPDF_Stream>(DataVector<uint8_t>(...), pdfium::MakeRetain<CPDF_Dictionary>())`
     with the content `BT /F1 12 Tf 3 Tc 5 Tw 150 Tz 4 Ts 1 0 0 1 10 20 Tm (Hello World) Tj ET` (no `q`/`Q`, so all
     four values are left set at the end of the stream).
   - `pdfium::MakeRetain<CPDF_Page>(doc.get(), page_dict)`, `ParseContent()`, expect 1 object.
   - Append a new text object: stock `Helvetica`, size 12, `Transform(CFX_Matrix(1, 0, 0, 1, 10, 50))`,
     `SetText("Hello World")`, `SetDirty(true)`, `AppendPageObject`. Then construct the generator and call
     `GenerateContent()`.
   - `page_dict->GetArrayFor("Contents")` is non-null with size 2.
   - Re-parse in a new `CPDF_Page` on the same `page_dict`; expect 2 objects.
     Object 0 (untouched stream): char space 3, word space 5, text matrix `a` 1.5, `d` 1, `e` 10, `f` 24.
     Object 1 (new stream): char space 0 (`Tc` reset), word space 0 (`Tw` reset), text matrix `a` 1 (`Tz` reset),
     `d` 1, `e` 10, `f` 50 (`Ts` reset). Use `EXPECT_FLOAT_EQ`. Without the reset object 1 would come back with 3, 5,
     `a` = 1.5 and `f` = 54.

8. Format your lines: `bash openpdfstudio/test.sh --format core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp
   core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp` (foreground, `timeout: 600000`), with the two files
   unstaged. It formats only the lines that differ from `HEAD`. In a fix round, `HEAD` is the patch commit, so only the
   lines changed since it are formatted; that is enough, because the committed lines were formatted in the first pass. Then read `git diff`: it may contain only the changes of steps 1-7. If
   `building.md` says the whole-file fallback was used and the diff shows any other changed line of Google's code,
   restore those lines with `git checkout -p` or by hand.

9. Run the generator tests: `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` (foreground,
   `timeout: 600000`). All 13 tests (9 existing, 4 new) pass and the last line is `test.sh: done, exit 0`.

10. Make the patch commit, staging **by name**.
    **D5 (owner):** May task 2's worker make and amend the patch commit itself, against the task-worker rule "Do not
    commit, stage, stash, switch branches or rewrite git history"? → Yes, for this run only: in implement and fix mode,
    task 2's worker may stage the two PDFium files by name, make the patch commit, amend it while
    `git branch -r --contains HEAD` is empty, and use `git checkout HEAD~1 -- <file>` / `git checkout HEAD -- <file>`
    for the revert check. The task file says that it overrides the general rule for these steps.
    **For these steps this task file overrides the worker rule "Do not commit, stage, stash, switch branches or rewrite
    git history", by D5.** Then:
    `git add core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`,
    then check with `git diff --cached --name-only` that exactly these two files are staged (nothing under
    `openpdfstudio/`, no `CLAUDE.md`).
    - If `git log -1 --format=%s` does not print `Write Tc and Tw when generating text object content`: `git commit`
      with this message (no `Bug:` line). If your session gives a `Co-Authored-By:` attribution line, add it after
      a blank line. If it gives none, add none. Never add any other trailer (no "Generated with" line, no other
      model name, no `Signed-off-by:`):

      ```
      Write Tc and Tw when generating text object content

      CPDF_PageContentGenerator::ProcessText() writes the text matrix, font,
      render mode and the TJ array, but not the character and word spacing.
      Content regenerated for a page whose text uses Tc or Tw therefore lays
      the text out differently. Write both operators when they are non-zero.

      Also reset Tc, Tw, Tz and Ts at the start of each regenerated stream,
      next to the other default graphics state. Earlier content streams can
      leave them set, and the written text matrix already includes the
      horizontal scaling and the text rise, so inherited values would be
      applied on top of it.
      ```

    - If it does print that subject (fix round or resumed run): check `git branch -r --contains HEAD` prints nothing,
      then `git commit --amend --no-edit`.

11. Check that the new tests catch the bug, against the committed patch.
    **D5 (owner):** May task 2's worker make and amend the patch commit itself, against the task-worker rule "Do not
    commit, stage, stash, switch branches or rewrite git history"? → Yes, for this run only: in implement and fix mode,
    task 2's worker may stage the two PDFium files by name, make the patch commit, amend it while
    `git branch -r --contains HEAD` is empty, and use `git checkout HEAD~1 -- <file>` / `git checkout HEAD -- <file>`
    for the revert check. The task file says that it overrides the general rule for these steps.
    **For these steps this task file overrides the worker rule "Do not commit, stage, stash, switch branches or rewrite
    git history", by D5.** Then:
    `git checkout HEAD~1 -- core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp` (puts back the unpatched generator in the
    index and working tree), run `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` (foreground,
    `timeout: 600000`), and confirm that exactly the four new tests fail (`ProcessTextWithCharAndWordSpace`,
    `ProcessDefaultGraphicsResetsTextState`, `TextStateRoundTrip`, `NewStreamDoesNotInheritTextState`) and the 9
    existing ones pass. Then `git checkout HEAD -- core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp` and check that
    `git status --short` no longer lists that file.

12. Run the full suites: `bash openpdfstudio/test.sh` with the procedure of "How to wait for a long run". Compare the
    `[  FAILED  ]` lines of the summary with the baseline in `openpdfstudio/building.md`. For a failure that is not in
    the baseline:
    - if it is caused by a mistake in this change, fix it in the working tree, repeat steps 8-9, amend the patch
      commit as in step 10, and repeat steps 11-12;
    - if the test's expectation is out of date because the new output is the correct one (for example an embedder
      test whose page regenerates content after a stream that leaves `Tc`, `Tw`, `Tz` or `Ts` set), do **not** change
      the test or its expected values: such expectations may differ per platform and renderer, and this build can
      only check Linux. Write the test name, the old and new value and your reasoning in the notes file and report
      `STATUS: blocked`, leaving the patch commit as it is.

13. Final check: `git log -1 --format=%s` prints `Write Tc and Tw when generating text object content`;
    `git show --stat HEAD` lists exactly `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp` and
    `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`; `git log -1 --format=%B` has the message of step 10
    and no mention of Open PDF Studio; `git status --short` shows nothing outside `openpdfstudio/`. Do not push.

## Acceptance criteria

- [x] `ProcessText` writes `<v> Tc ` and `<v> Tw ` after `<mode> Tr ` exactly when the values are non-zero, with
      `WriteFloat` formatting; the comment block lists `Tc` and `Tw`.
- [x] `ProcessDefaultGraphics` writes `0 0 0 RG 0 0 0 rg 1 w 0 J 0 j 0 Tc 0 Tw 100 Tz 0 Ts\n` followed by the
      `gs` operator, with the five-line comment of step 2 (starting "Writes the default graphics state ...") above the
      function.
- [x] `cpdf_pagecontentgenerator.h` is unchanged; no new public function.
- [x] The four new tests exist with the names and checks of steps 4-7, `TextStateRoundTrip` takes
      `out.unsigned_span()` once, and the existing `ProcessStandardText` and `ProcessText` tests are unchanged.
- [x] `bash openpdfstudio/test.sh 'CPDFPageContentGeneratorTest.*'` exits 0 with 13 tests passed.
- [x] With `cpdf_pagecontentgenerator.cpp` taken from the commit before the patch, exactly the four new tests fail
      (step 11).
- [ ] A full `bash openpdfstudio/test.sh` shows no failure beyond the baseline in `building.md`; no test expectation
      was changed. **Met except "no test expectation was changed":** the full run passes (unit 1137/1137, embedder
      883/883), but only after two expected sizes in `fpdfsdk/fpdf_save_embeddertest.cpp` were updated by the owner's
      ruling (see Deviations).
- [x] The diff of the patch commit has no reformatted or otherwise changed lines of Google's code outside the change.
- [ ] The patch commit (the commit with subject `Write Tc and Tw when generating text object content`, which is `HEAD`
      when the worker finishes) is a single commit whose `git show --stat` lists only
      `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp` and `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`;
      its message is the one of step 10 and mentions nothing about Open PDF Studio. **Met except the file list and
      message:** it is a single commit (`f476d5c3a`) that mentions nothing about Open PDF Studio, but by the owner's
      ruling it also lists `fpdfsdk/fpdf_save_embeddertest.cpp`, and its message has a third paragraph explaining the
      two updated sizes (see Deviations).
- [x] When the worker finishes, `git status --short` shows nothing outside `openpdfstudio/`, and the worker has not
      pushed.
- [x] Build and tests pass.

## Out of scope

- Recording the patch in `openpdfstudio/patches.md` (task 3).
- An embedder test for `Tc` (patches.md asks for one only if upstream asks), a `Bug:` line, `git cl upload`.
- Changing embedder test expectations (step 12: blocking, for the owner to decide).
- Pushing: the run pushes `openpdfstudio/8100` to `origin` after the task (D4); the worker does not push, and nobody
  pushes to `upstream`.
- Text state that a regenerated stream used to leave for later, untouched streams: the regenerated stream is wrapped
  in `q ... Q`, as for colours and line width today. Not fixed.
- The optional patches of patches.md section 2, and the app side (app epic 035).

## What was done

Patch commit: `f476d5c3a Write Tc and Tw when generating text object content` (local, on `openpdfstudio/8100`; it was
first made as `dabe5cbf1` and amended once by the owner's ruling). The fork-file commit that records this task is a
separate commit.

- `core/fpdfapi/edit/cpdf_pagecontentgenerator.cpp`: `ProcessText` writes `<v> Tc ` and `<v> Tw ` (with `WriteFloat`)
  after `<mode> Tr ` when the values are non-zero, and its comment block lists both operators.
  `ProcessDefaultGraphics` now ends its first line with `0 Tc 0 Tw 100 Tz 0 Ts`, so every regenerated or new stream
  starts by resetting the four text state parameters; the five-line comment of step 2 sits above it. Exactly the code
  of steps 1-2; the header is unchanged.
- `core/fpdfapi/edit/cpdf_pagecontentgenerator_unittest.cpp`: the fixture helper `TestProcessDefaultGraphics`, the
  include of `cpdf_array.h`, and four new tests: `ProcessTextWithCharAndWordSpace`,
  `ProcessDefaultGraphicsResetsTextState`, `TextStateRoundTrip` (Tz/Ts folded into `Tm`, round trip with equal
  `GetRect()`) and `NewStreamDoesNotInheritTextState` (the D2 test: an untouched stream leaving 3 Tc, 5 Tw, 150 Tz,
  4 Ts, followed by a new stream whose text comes back with 0, 0, `a` = 1, `f` = 50).
- `fpdfsdk/fpdf_save_embeddertest.cpp`: expected saved sizes in `SaveWithoutSubsetWithNewText` (5004 -> 5017) and
  `SaveWithSubsetWithNewText` (4454 -> 4467), by the owner's ruling.
- Checks: the 13 generator tests pass; with the generator taken from the commit before the patch, exactly the four new
  tests fail; full run: `pdfium_unittests` 1137/1137, `pdfium_embeddertests` 883/883 (Linux, Docker).
- Decision kept from D2: the stream-start reset is unconditional, also for streams without text.

## Deviations

- The first full run (step 12) failed the two embedder tests above, because the regenerated content stream now starts
  with `0 Tc 0 Tw 100 Tz 0 Ts` and the saved files grow by 13 bytes (compressed). The worker stopped as step 12
  requires. The owner ruled to keep the reset unconditional, update the two expected sizes inside the patch commit and
  explain them in its message. So the patch commit touches three files instead of two, its message has a third
  paragraph beyond the one of step 10, and two test expectations were changed. No other test was affected.
- The new sizes were measured on Linux only; other platforms are not checked by this build.

## Review

One review round (Docker build and full run of HEAD `f476d5c3a`): every acceptance criterion met apart from the two
ruled deviations, no findings. The only problem in the task was the step 12 block on the two saved-size expectations,
resolved by the owner's ruling before the review.

## Open items

- The commit's `Co-Authored-By:` trailer names the model of the session that made it; if the patch is offered upstream
  with `git cl upload`, decide whether to keep that trailer and add a `Bug:` line then.
- If upstream or another platform's bots report different saved sizes for the two embedder tests, the expectations may
  need per-platform values.
