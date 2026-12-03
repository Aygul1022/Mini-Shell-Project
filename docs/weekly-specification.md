# Mini Shell — Weekly Progress and Planning Report

Report date: **30 November 2026**. Team: **Aygül Rana Özcan, Ümran Akpınar, Sami Yusuf**.

## Implementation update — 30 November

At Aygül's request, the three-week plan was brought forward into one integration
effort on `codex/full-shell-integration`. JobTable and executor/UI branch history
were integrated through Git. Aygül's TerminalSession contract was preserved and
Ümran's MainWindow adapted. Additional work connects real process groups to
JobTable, implements jobs/fg/bg dispatch, terminal ownership/signals, periodic
child collection, explicit pipeline redirection, and bounded shutdown cleanup.
The GUI now requests shell termination asynchronously after close confirmation;
copy uses Ctrl+Shift+C. An optional GUI build, automated tests, and a build/demo
guide were added with assistant implementation support.

Observed agent WSL results: the final build passed all five CTest groups in
8.71s, including 18 shell regression cases, five real-PTY cases, offscreen
GUI session validation, JobTable checks and the parser-to-JobTable contract.
A command-line demo rehearsal verified pipeline output, redirection to a file,
and recovery from a syntax error. See [the test record](../tests/testing.md).
Manual GUI acceptance is pending. The historical
three-week table below remains the original plan; completion of implementation
does not imply that final presentation, peer review, or manual GUI acceptance
has happened. Built-in pipeline/redirection support and full Bash compatibility
remain outside the agreed implemented scope.

See [integrated-shell-guide.md](integrated-shell-guide.md) for current architecture,
build commands, shutdown policy and demo. Earlier current-status paragraphs below
are dated snapshots and are superseded by this update.

## Latest review and Aygül's three-week completion plan

This update supersedes the current-status language in the dated 13 November snapshot below. The project is now in Week 10. The original eight-week horizon was a planning assumption, not a confirmed deadline. "Final three weeks" is provisionally interpreted as the current week and the following two weeks: 27 November–17 December. These dates need adjustment if the instructor's final deadline differs. Planned tasks are not reported as completed history.

### Source baseline checked on 30 November

- Ümran's newer delivery is [commit 924d235](https://github.com/Aygul1022/Mini-Shell-Project/commit/924d235f02d707163a57facab787a32104fe6b8d), on `feature/jobtable-integration`, recorded 17 November at 00:50 Europe/Istanbul (16 November UTC). It adds Job/JobTable and unit/interface tests. This belongs to Week 8; it does not replace the earlier UI branch's contribution.
- Its parser-to-JobTable test uses simulated PID 4242 and explicitly launches no process. Its main.cpp still rejects background execution and redirection inside pipelines. Therefore this is data-contract integration, not complete job control.
- This branch retains Aygül's QTermWidget-derived TerminalSession with `isActive()`. The older UI branch still points to `87908f3`; do not assume the MainWindow API mismatch identified there has been resolved in a combined application.
- Sami's [commit b07d993](https://github.com/Aygul1022/Mini-Shell-Project/commit/b07d9936de039af16c7451f28b21a1389f8c4f8f), 15 November, on `feature/executor-exit-status`, adds shared redirection handling and applies explicit redirection after pipeline connections. The inspected functions return integer statuses. This is additional Week 8 executor work, not yet connected by the dispatcher inspected in Ümran's branch.
- Aygül's remote feature branch remains at `21f35b9`. No source was merged, copied or compiled during this report update. New teammate tests were inspected as source, not executed. Earlier user-passed tests remain evidence for their original revision only.

### Aygül — completed foundation

Shell loop, input/EOF handling, cd/pwd/help/exit, parser dispatch and syntax-error handling; foreground executor, single-command redirection and pipeline integration; 17-test regression evidence; persistent terminal-session prototype, startup checks, session-ended notification, guarded closure, user-tested UI checks and integration documentation. Teammates retain authorship of their parser, executor, JobTable and MainWindow implementations.

### Three-week plan — proposed work and acceptance gates

| Project week | Aygül's implementation/integration work | Coordination / dependencies | Required evidence before marking complete |
| --- | --- | --- | --- |
| Week 10: 27 November–3 December (remaining work scheduled from 30 November) | Establish one integration baseline from the reviewed teammate branches; reconcile MainWindow and TerminalSession APIs; connect the newer executor status contract and enable pipeline redirection only once the implementation and caller agree. Update help restrictions to match actual behaviour. | Ümran reviews the session/MainWindow contract; Sami confirms return-value semantics and redirection precedence. Preserve contributors' Git history and existing local report changes. | CLI and GUI build from one revision; existing tests rerun; new pipeline+redirection case succeeds, missing-file case recovers; UI session checks pass. |
| Week 11: 4–10 December | Connect the shell interface to real job results: persistent JobTable ownership, display of job identifiers/status, jobs dispatch and completion notifications. Coordinate session lifecycle and Ctrl+C behaviour; implement fg/bg dispatch only against agreed working executor APIs. | Sami owns actual background spawning, process groups, waiting/reaping and signal mechanics; Ümran reviews JobTable contracts. Do not substitute fake PIDs or remove background guards before these APIs work. | Background command returns the prompt promptly, jobs reports real processes, completion is recorded without zombies; foreground execution remains correct. Verify interrupt and closing behaviour in CLI/GUI. If executor support is unavailable, mark dependent features blocked and continue independent tests/documentation. |
| Week 12: 11–17 December | Stabilize the integrated revision, resolve remaining defects in owned modules, finish architecture/workflow and setup instructions, prepare normal/edge demo cases and individual commit explanation. | All three review the release candidate; agree and disclose any unmet original requirements. Built-ins in pipelines/redirection require an explicit scope decision. | Reproducible clean build, regression and GUI results tied to a commit, startup and shutdown checks, demo rehearsal with outputs, accurate contribution report and documented limitations. |

No hours or numeric completion percentage are inferred. Each implementation remains subject to Aygül's explanation/approval/user-test workflow. Finishing this plan requires the stated teammate APIs; UI work alone cannot satisfy background/job-control requirements. No work is backdated into the elapsed part of Week 10.

### Historical gaps and attribution updates

The new commits above extend Week 8 evidence: Ümran delivered JobTable/interface tests; Sami delivered pipeline-redirection changes. No verified new activity is assigned to Week 9 (20–26 November). Week 10 (27 November–3 December) records this source review and planning update only; planned implementation has not been completed.

Project start: **25 September 2026**, as confirmed by the user. Project weeks run from Friday to Thursday. The eight-week planning period ends on 19 November 2026; this is not a confirmed instructor deadline. The project is currently in Week 8. Actual contributions and proposed future work are recorded separately.

## Current progress summary for the instructor

The team has integrated the C++ shell core, parser/tokenizer, built-in commands, and foreground execution modules. The integrated shell supports input/output redirection for individual external commands and foreground pipelines of external programs. All 17 integration tests passed in Aygül's Ubuntu environment, supported by the 16 October conversation and test record. The 22 October demo rehearsal demonstrated command execution, redirection, and pipeline output. On 31 October, Aygül reported that the instructor was pleased with the demonstrated progress and requested weekly contributions by team member; the precise presentation date has not been inferred from that report.

Ümran's JobTable implementation remains separate from actual background execution in the inspected shell. PR #3 and PR #4 were open when checked on 31 October; these statuses have not been refreshed. Aygül developed and user-tested a persistent Qt/QTermWidget terminal session, recorded in commit `21f35b9` on 8 November. Ümran added a main window, menus and a root CLI/GUI build in PR #6. As checked on 13 November, PR #6 is open and unmerged, targeting `feature/executeCommandandtest`. Its alternative TerminalSession API requires reconciliation with Aygül's tested component. A combined GUI build has not yet been verified. The latest user-pasted shell test result was 17 tests in 1.279s, OK; this does not certify the combined revision.

## 1. Actual contributions — evidence-based weekly record

### Week 1 — 25 September–1 October

| Member | Actual work | Evidence / status |
| --- | --- | --- |
| Aygül | Detailed activities for this period have not yet been supplied. | Team confirmation required. |
| Ümran | Detailed activities for this period have not yet been supplied. | Team confirmation required. |
| Sami | Detailed activities for this period have not yet been supplied. | Team confirmation required. |

The project start date is confirmed. There is no separate evidence establishing that topic selection, research, or task allocation occurred during this week. These activities can be added if confirmed by the team.

### Week 2 — 2–8 October

Dated activity details are unavailable for all three members. The earliest inspected Git record is from 9 October; this does not establish that no work occurred before that date. Preparatory activities and individual responsibilities await team confirmation.

### Week 3 — 9–15 October

| Member | Actual contribution | Evidence / limitations |
| --- | --- | --- |
| Aygül | Project skeleton, initial shell loop and prompt; subsequent input/EOF improvements, cd/pwd/help/exit built-in development, and module organization. | 9 October: `6104216`, `25ec652`; 15 October: `4e0369d`; implementation and user-test records in the conversation. Commit dates show when work was recorded. |
| Ümran | Typed tokens, quote handling, tokenizer error checks; parser support for redirection, pipelines, and background syntax; parser tests. Job and JobTable development was recorded separately. | 13 October: `a8aeb20`, `6a07f9f`, `6b0e0a3`; 15 October: `e38759a`, `989356a`, `2a69ba8`, `abdf4e1`; JobTable: `2ecd790`, `314eae8`, `a306f97`. Parser PR #2 merged into main on 15 October. |
| Sami | Single-command process executor, input/output redirection, multi-stage pipeline executor, shared Command/Pipeline interface, and error messages. | 9 October: `84e408c`; 10 October: `6c2fdac`, `bfab540`; 14 October: `19f7b14`, `d536ea9`. Shared-interface PR #1 merged into main on 14 October. |

### Week 4 — 16–22 October

| Member | Actual contribution | Evidence / limitations |
| --- | --- | --- |
| Aygül | Integrated parser and executor through Git; connected foreground dispatch, single-command redirection, and pipelines; updated built-in restrictions and tests. Successive Ubuntu test suites contained 9, 11, 14, and 17 tests. Rehearsed the demo. | 16 October: `61806c9`, `57b31f2`, `c0ca022`, `40cb432`; PR #4; tests/testing.md. Final result: 17 tests in 1.971 seconds, OK. User-provided rehearsal output on 22 October. |
| Ümran | A team message describing parser/JobTable completion and integration coordination was supplied by the user. | The message's precise sending date was not verified. No new code delivery is definitively assigned to this week. |
| Sami | His existing executor interface was used in Aygül's integration; a review request and coordination for subsequent executor work were initiated. | PR #4 review request. No new implementation or PR approval by Sami during this week was verified. |

Team documentation: README PR #5 merged into main on 22 October. Its author was not independently verified for this report, so it has not been attributed to a particular member.

### Week 5 — 23–29 October

| Member | Actual contribution | Evidence / limitations |
| --- | --- | --- |
| Aygül | Troubleshooting of terminal paste markers, incorrect working directory, and the distinction between Bash and mini-shell during demo preparation. | User terminal output dated 23 October. These attempts were not counted as a new successful build or feature test. |
| Ümran | No new activity specifically dated to this week was supplied. | Team confirmation required. |
| Sami | No new activity specifically dated to this week was supplied. | Team confirmation required. |

The user confirmed that a presentation to the instructor took place. Its exact date and individual presentation contributions remain unconfirmed, so they have not been assigned definitively to a particular week.

### Week 6 — 30 October–5 November

| Member | Actual / reported contribution as of 31 October | Status |
| --- | --- | --- |
| Aygül | Communicated instructor feedback and requested weekly individual reporting and a standalone terminal window. This report and the Weekly Specification skill were prepared with assistant support. | Reporting created; UI not yet implemented. |
| Ümran | No new individual deliverable for this week has been reported. | Awaiting confirmation. |
| Sami | No new individual deliverable for this week has been reported. | Awaiting confirmation. |

### Week 7 — 6–12 November

| Member | Actual contribution | Evidence / limitations |
| --- | --- | --- |
| Aygül | Developed the persistent TerminalSession, standalone test window and build configuration; implemented startup path validation, session-end notification and guarded closure. Prepared the integration guide and test records with assistant support. | Commit `21f35b9`, 8 November. User confirmed all six UI checks, including both startup-error cases. Shell regression: 17 tests in 1.279s, OK. Initial missing libutf8proc development dependency and subsequent recovery are recorded in tests/testing.md. |
| Ümran | Added MainWindow, GUI entry point, clipboard menus, theme/font settings, root CLI/GUI CMake targets and an alternative TerminalSession wrapper. | PR #6 opened 12 November at 23:41 Europe/Istanbul; inspected head `87908f3`. Manual GUI tests are reported in the PR, not independently rerun. Delivery on a feature branch, not a verified integration with Aygül's component. |
| Sami | No new individually verified implementation for this week is available in the inspected evidence. | Awaiting team confirmation; this does not imply no work occurred. |

Aygül's UI contribution is implementation and testing, not merely evaluation of another prototype. Ümran's main-window/build work is recorded separately. Appearance and clipboard work overlaps the proposed UI allocation to Sami and needs coordination.

### Week 8 — 13–19 November — in progress

| Member | Actual / reported activity as of 13 November | Status |
| --- | --- | --- |
| Aygül | Requested source comparison and contribution/calendar corrections; supplied the instructor's Demo 2 checklist. Reviewed integration issues and updated this report with assistant support. | Review/documentation; no merge or combined-build test performed. |
| Ümran | Existing GUI branch and supplied alternative report were reviewed. | No additional implementation assigned to this week without dated evidence. |
| Sami | No new dated implementation or test result supplied. | Awaiting confirmation. |

## 2. Original eight-week roadmap — historical plan, not current assignments

The table below preserves the original planning snapshot. Current proposed assignments and known gaps are in Sections 5–6; the table is not evidence that its acceptance criteria were achieved.

Themes for the first five weeks are retrospective classifications. Undocumented preparatory activities are not treated as completed work. The final three weeks are conditional targets for the expanded UI scope; feasibility must be reassessed once the actual deadline and terminal component are agreed.

| Week | Theme / objective | Aygül | Ümran | Sami | Status / completion criterion |
| --- | --- | --- | --- | --- | --- |
| 1 | Requirements and task allocation | Define shell scope | Define syntax scope | Define process scope | Proposed initial theme; historical completion unconfirmed. |
| 2 | Design and module contracts | Loop and dispatcher design | Token/parse-result design | Command/executor contract | Proposed preparation theme; historical completion unconfirmed. |
| 3 | Initial modules | Loop and built-ins | Tokenizer/parser, JobTable | Executor, redirection, pipes | Implementations supported by the commits above. |
| 4 | Foreground integration | Git integration and tests | Parser-interface support | Executor-interface support | Integrated 17-test result available; individual support activities may require attribution/date confirmation. |
| 5 | Demo and feedback | Demo preparation and troubleshooting | Proposed parser presentation | Proposed process presentation | Presentation reported; date and speaking responsibilities unconfirmed. |
| 6 | UI architecture and decisions on remaining work | Window workflow and initial Qt/terminal prototype plan | Proposed error scenarios, JobTable contract, and UI acceptance criteria | Proposed PTY, process-group/signal requirements, and pipeline-redirection work | Subject to team agreement; prototype should launch the existing C++ shell and preserve the 17-test baseline. |
| 7 | Terminal connection and bounded integration | UI–shell connection, responsive window, exit lifecycle | Parser/job integration-test support and consistent diagnostics | PTY resize/signal behavior and agreed executor gaps | Shell runs within GUI; Ctrl+C/Ctrl+D and resizing tested. Add background behavior only when its APIs and tests are ready. |
| 8 | Stabilization, reporting, and presentation | Architecture/workflow documentation, setup, demo | Scenario and regression report | Process and resource-cleanup review | Reproducible build, CLI/GUI test results, and an explicit list of incomplete scope. |

Assignments for the final three weeks are **proposals**, not completed work or confirmed team commitments. Writing full terminal emulation from scratch or delivering all job-control features within the same period would require revisiting the eight-week target. Background/job management remains part of the original requirements; adding a UI neither completes nor cancels it.

## 3. Original UI decision draft — historical snapshot from 31 October

Goal: operate the existing C++ shell in a dedicated terminal window on Ubuntu/WSL2. Proposed structure: a Qt-based window, a suitable terminal component/PTY connection, and a separate mini-shell process. The same shell process remains alive across commands, preserving state changes such as cd. The UI event loop must remain responsive while a foreground program runs.

Error responsibilities: the tokenizer/parser validates syntax; the executor produces system-call and program-launch diagnostics; the UI reports startup, connection, and lifecycle errors. stdout and stderr typically share a PTY, so reliably classifying errors cannot be based solely on guessing from displayed text; shell-generated diagnostics need an agreed design. Use of an existing component such as QTermWidget must be checked against the instructor's library rules and environment compatibility. Windows/WSLg compatibility was not tested locally in this session.

## 4. Evidence and follow-up

- Detailed test history: [tests/testing.md](../tests/testing.md).
- [PR #1 — shared interface](https://github.com/Aygul1022/Mini-Shell-Project/pull/1): merged.
- [PR #2 — parser/tokenizer](https://github.com/Aygul1022/Mini-Shell-Project/pull/2): merged.
- [PR #3 — JobTable](https://github.com/Aygul1022/Mini-Shell-Project/pull/3): open when checked on 31 October.
- [PR #4 — shell/executor integration](https://github.com/Aygul1022/Mini-Shell-Project/pull/4): open when checked on 31 October; targets feature/process-execution.
- [PR #5 — README](https://github.com/Aygul1022/Mini-Shell-Project/pull/5): merged on 22 October.
- Local Git inspection on 31 October: latest development commit `40cb432`. Existing local changes to tests/testing.md and an output.txt file were preserved while preparing this report.

The historical draft above is superseded by the implementation evidence in Week 7 and the current decisions below. Ubuntu/WSL graphical operation has since been confirmed by Aygül's user tests.

## 5. Current integration decisions and proposed remaining work

- Aygül's TerminalSession inherits QTermWidget and exposes `isActive()`. Ümran's wraps a QTermWidget in QWidget and exposes `isRunning()` and `terminalWidget()`. Choose one interface and update MainWindow, prototype tests and documentation together; direct replacement breaks callers.
- Aygül's host remains visible after exit; Ümran's closes automatically. Agree on the desired behaviour. Neither session API currently distinguishes a normal exit from a crash.
- PR #6 assigns Ctrl+C to Copy. Prefer Ctrl+Shift+C for copying and coordinate proper terminal interrupt behaviour separately; removing a shortcut alone does not implement signal/process-group handling.
- A successful start() is a launch request, not verified exec success. Preserve startup-error tests and terminal diagnostics.
- Re-run the existing shell suite and GUI checks on the reconciled build. Do not transfer earlier passing results to an untested merged revision.
- Single-command external redirection and external foreground pipelines are supported. Pipeline redirection, built-ins with redirection/in pipelines, and background execution remain rejected in Aygül's inspected branch. JobTable and parsing `&` do not constitute integrated job control.

| Member | Proposed remaining assignment | Completion evidence |
| --- | --- | --- |
| Aygül | Reconcile the session interface with Ümran, preserve test coverage, coordinate lifecycle and remaining shell integration, maintain architecture/test records. | Reviewed common API and fresh combined-build results. |
| Ümran | Adapt MainWindow and shared build to the common component; reconcile reporting; support parser/JobTable integration boundaries. | Working main window and build without incompatible duplicate components. |
| Sami | Review signals/process groups and cleanup, coordinate background and pipeline-redirection gaps, agree remaining appearance/interaction tasks already partly implemented by Ümran. | Scoped changes and tests; jobs/fg/bg only claimed when integrated and verified. |

These are proposed next steps, not completed work or a guarantee of finishing by 19 November. Confirm the final deadline before extending the schedule.

## 6. Milestone 2 requirements and evidence

The instructor email supplied by Aygül schedules Demo 2 for **Friday, 13 November 2026**. The attached timetable was not supplied, so the team's presentation time is unknown. No outcome for this demo has yet been reported.

| Instructor requirement | Preparation / current evidence |
| --- | --- |
| Approximately 40–80% complete; prioritize core features | Explain working and remaining features; no unsupported numerical completion claim. Final polishing and extended documentation remain secondary to integration. |
| Live core logic from start to finish | Show shell startup, built-ins, external commands and a foreground pipeline. |
| All individual modules in one running build | CLI foreground integration tested; reconcile and test the combined UI before claiming full GUI integration. |
| At least two tests, including an edge case | Proposed normal case: `echo hello` piped through `cat` and `wc -c` produces 6. Edge: trailing pipe gives syntax error, then `echo recovered` succeeds. Verify on the demo build. |
| Outputs and metrics | Show terminal output, a redirection-created file and actual test count/time. Earlier 17-test runs belong to the previously tested shell revision. |
| Individual Git contributions | Explain Aygül's core/integration and session prototype, Ümran's parser/JobTable and main-window work, Sami's executor/pipes/redirection using relevant commits. Distinguish implementation from merge activity. |

## 7. Update evidence and attribution corrections

- Local history: `21f35b9` (8 November session prototype), `7d63558` (31 October report), `40cb432` (16 October foreground integration).
- [PR #6](https://github.com/Aygul1022/Mini-Shell-Project/pull/6): open and unmerged on 13 November; head `87908f3`; base `feature/executeCommandandtest`. Source reviewed, author-reported tests not independently rerun.
- [Terminal-session integration guide](terminal-session-integration.md) describes Aygül's prototype and needs updating if the common API changes.
- The supplied alternative report uses 28 September and skips 26 October–8 November. This report preserves the confirmed 25 September start and continuous Friday–Thursday weeks.
- Early-week planning claims, additional JobTable refinements, waitpid work and README authorship in that report require dated evidence/team confirmation before assigning them to specific weeks. Absence of verification does not mean those activities did not happen.
- Pending: early-week confirmations, final deadline, earlier presentation details, new Sami evidence, agreed API, combined-build results and Demo 2 outcome.
