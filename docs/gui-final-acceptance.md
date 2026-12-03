# Final GUI acceptance checklist (3 December 2026)

**Owner:** Sami (visual/interaction review); Aygül and Ümran for session lifecycle and integrated GUI behavior.
**Candidate build:** Aygül's `codex/full-shell-integration` branch *once published*.
**Status:** TEST PLAN ONLY — no interactive GUI results have been observed or certified in this record.

## Before starting

1. Obtain the published integrated branch and build the CLI and GUI executables from a clean build directory, following that branch's instructions.
2. Open the actual MiniShell GUI (Qt 6/QTermWidget) on Ubuntu/WSL. Verify the prompt appears. Record the commit SHA and build output.
3. Perform tests in a disposable working directory, not in the project repository. Mark each result **Pass/Fail/Blocked** and record the visible result, rather than marking unrun tests as passed.
4. Keep a second Ubuntu terminal open to inspect child processes when closing the GUI.

## Required interactive checks

| ID | Action | Expected result | Result |
| --- | --- | --- | --- |
| GUI-01 | Run `echo GUI_COPY_OK`; select its output, press **Ctrl+Shift+C**, paste into an external text editor | Clipboard contains exactly the selected output | Not run |
| GUI-02 | Copy `echo GUI_PASTE_OK` from an external editor, focus MiniShell, press **Ctrl+Shift+V**, then Enter | One command is entered; `GUI_PASTE_OK` appears once | Not run |
| GUI-03 | Run `sleep 15` in the MiniShell terminal, then press **Ctrl+C** | Foreground sleep is interrupted, the prompt returns and the GUI stays open; Ctrl+C must **not** activate Copy | Not run |
| GUI-04 | Run `sleep 15`, press **Ctrl+Z**, then try `jobs`, `bg`, `fg`, and Ctrl+C as appropriate | Job state/foreground/background transitions are correct, the shell does not exit | Not run |
| GUI-05 | With an active shell, click the window close button, then choose **Cancel/No** | Window remains open, shell and jobs remain usable | Not run |
| GUI-06 | Start `sleep 60 &`, note the job PID from `jobs`, click close and choose **Confirm/Yes**; check the PID from a second terminal with `ps -p PID -o pid=,stat=,cmd=` | Window closes; shell and its tracked children terminate or are reaped; no orphaned `sleep` remains | Not run |
| GUI-07 | Enter `exit` when no jobs are active | A session-ended notification appears; window follows the agreed design (currently reported to remain open for output inspection) | Not run |
| GUI-08 | Select several lines, scroll the terminal history, resize the window and try configured font-size controls if present | No freeze, lost focus, corrupted output, or accidental command execution | Not run |

## Process/executor regression check

In MiniShell, create test data and run the pipeline:

```sh
echo 'error one' > /tmp/minishell-qa-input.txt
echo 'ok' >> /tmp/minishell-qa-input.txt
echo 'error two' >> /tmp/minishell-qa-input.txt
cat < /tmp/minishell-qa-input.txt | grep error > /tmp/minishell-qa-output.txt
cat < /tmp/minishell-qa-output.txt
```

Expected displayed lines: `error one` and `error two`, without `ok`. Repeat output redirection with `>>` to verify append. Run only in the integrated candidate; a standalone process executor can support this while an older shell dispatcher still rejects the syntax. Mark this separately from the UI tests.

## Known code-review concerns (historical PR, not new integrated build)

As inspected on 3 December 2026 in [PR #6](https://github.com/Aygul1022/Mini-Shell-Project/pull/6), `src/ui/MainWindow.cpp` associates **Ctrl+C** with the Copy QAction, and `closeEvent()` shows a warning and rejects active-session closure rather than presenting a confirmation flow. The `sessionEnded` callback calls `close()` automatically. These observations apply to the older `feature/ui-main-window` branch, **not to the as-yet-unpublished full integration branch**. Verify the new version before reporting any bug or making changes.

## Results / evidence to fill in after execution

- Integrated commit SHA: `PENDING`
- Build (CLI / GUI): `NOT RUN`
- Tester / date / environment: `PENDING`
- GUI-01 … GUI-08: `NOT RUN`
- Pipeline redirection: `NOT RUN`
- Screenshot or terminal transcript location: `PENDING`
- Defects and links to fixes: `NONE VERIFIED ON THE INTEGRATED BUILD`

**Release gate:** Do not claim "final GUI passed" until real-window checks, close confirmation and process cleanup have been observed on the exact build being demonstrated. Do not merge GUI branches or overwrite Aygül's TerminalSession / Ümran's MainWindow without their integration review.
