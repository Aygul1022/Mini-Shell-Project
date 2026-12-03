# Integrated Mini Shell — build, architecture and demo

## Build in Ubuntu/WSL

Install the Ubuntu 26.04 development packages once:

```bash
sudo apt install build-essential cmake pkgconf qt6-base-dev libqtermwidget6-2-dev libutf8proc-dev python3
```

From the repository root:

```bash
cmake -S . -B build-integration
cmake --build build-integration -j4
ctest --test-dir build-integration --output-on-failure
./build-integration/mini-shell-gui
```

For a terminal-only build, use `-DBUILD_GUI=OFF` in a separate build directory.
The GUI locates `mini-shell` beside its own executable. An optional first argument
overrides the shell path, and a second argument selects the starting directory.

## Ownership and control flow

The integration branch preserves Ümran's JobTable and MainWindow commits and
Sami's executor/redirection commits. Aygül's TerminalSession API is retained.
The new JobControl adapter combines the JobTable with real process-group
lifecycle handling and reuses Sami's redirection helper. It launches all external
commands through one job-aware pipeline path; the original executor APIs remain
available, but the interactive dispatcher no longer uses their blocking wait path.

```mermaid
flowchart TD
    GUI[Qt MainWindow] --> TS[TerminalSession / QTermWidget PTY]
    TS --> Loop[Shell input polling and parser]
    Loop --> Builtins[Parent built-ins: cd pwd help exit jobs fg bg]
    Loop --> JC[JobControl: fork and process groups]
    JC --> Redirect[Pipeline descriptors and explicit redirection]
    Redirect --> Exec[execvp external programs]
    JC --> Table[JobTable plus per-process state]
    Table --> Notify[Completion notifications and jobs output]
```

Each pipeline has one process group. Parent and child both establish the group;
a launch gate prevents commands from reading the terminal before foreground
ownership is transferred. Explicit file redirection is applied after pipe
connections. The parent closes unused pipe ends; children close inherited ends
before exec. All stages launch before foreground waiting begins.

Foreground jobs receive terminal ownership. Ctrl+C and Ctrl+Z go to that process
group, not the shell. The shell restores its terminal ownership/settings after
waiting. `fg %ID` transfers ownership and resumes the group; `bg %ID` resumes it
without terminal ownership. Background terminal readers may stop with SIGTTIN.

The shell polls input every 100 ms and collects child status with nonblocking
waitpid between reads. JobTable records whole-job status while JobControl tracks
each member so one exited stage does not prematurely complete a pipeline.
Notifications may appear beside a partially typed prompt; line editing/redrawing
and command history are not implemented.

## Shutdown

`exit`, EOF, SIGTERM and SIGHUP end the shell and clean up its tracked jobs.
Shutdown sends SIGHUP/SIGCONT and then SIGKILL, and reaps remaining children.
This is a bounded termination policy, not a graceful save opportunity for jobs.
Detached processes that deliberately leave the tracked process groups are not
managed by this educational shell.

The main GUI offers confirmation when closing an active session. On approval it
sends SIGTERM to the shell and waits asynchronously for sessionEnded before
closing. Normal shell exit leaves the terminal visible for inspection. Copy uses
Ctrl+Shift+C; Ctrl+C is reserved for the terminal. The separate prototype host
retains its original close guard for historical test coverage.

## Demo (enter commands one at a time)

```text
help
echo hello | cat | wc -c
echo error > input.txt
cat < input.txt | grep error > output.txt
cat output.txt
sleep 10 &
jobs
fg %ID
```

Replace ID with the printed job ID. Press Ctrl+Z during the foreground sleep,
then use `jobs`, `bg %ID`, and `fg %ID`; press Ctrl+C to interrupt it. For an edge
case enter `echo hello |`, then `echo recovered`. Use a temporary demo directory
so the redirection examples do not overwrite project files.

## Limits and verification boundaries

Built-ins in pipelines/background and built-in redirection remain explicitly
unsupported. Variable/tilde expansion, escaping and full Bash syntax are not
implemented. The final pipeline stage supplies the status. A plain `exit` or
EOF returns the last command status to the parent process. `$?` expansion is
outside the current shell syntax.
GUI start success is a launch request, not an exec-success handshake; abnormal
session exit does not yet carry a detailed reason to the GUI.

See tests/testing.md for actual build/test evidence. Automated offscreen GUI tests
verify the session component, not visual appearance or a human's confirmation
dialog interaction. Final presentation and user demo acceptance require the team.
