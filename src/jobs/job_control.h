#pragma once
#include "job_table.h"
#include "../command.h"
#include "../process/redirection.h"
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <map>
#include <unistd.h>
#include <sys/wait.h>
#include <termios.h>

inline volatile sig_atomic_t shellStopRequested = 0;
inline void requestShellStop(int) { shellStopRequested = 1; }

// The shell owns all job bookkeeping; signal handlers never touch containers.
class JobControl {
    struct State { Job job; std::map<pid_t, int> status; int result = 0; };
    JobTable table;
    std::map<int, State> states;
    bool interactive = tcgetpgrp(STDIN_FILENO) != -1;
    pid_t shellGroup = getpgrp();
    termios shellModes{};
    void update(pid_t pid, int status) {
        for (auto& entry : states) {
            auto& s = entry.second;
            if (!s.status.count(pid)) continue;
            s.status[pid] = WIFSTOPPED(status) ? 1 : WIFCONTINUED(status) ? 0 : 2;
            if (pid == s.job.pids.back() && (WIFEXITED(status) || WIFSIGNALED(status)))
                s.result = WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
            bool done = true, stopped = true;
            for (auto item : s.status) { done &= item.second == 2; stopped &= item.second != 0; }
            s.job.status = done ? JobStatus::Done : stopped ? JobStatus::Stopped : JobStatus::Running;
            table.updateJobStatus(entry.first, s.job.status);
            return;
        }
    }
    int waitJob(int id) {
        auto& s = states.at(id);
        while (s.job.status == JobStatus::Running && !shellStopRequested) {
            int status;
            pid_t pid = waitpid(-s.job.pgid, &status, WUNTRACED);
            if (pid > 0) update(pid, status);
            else if (errno != EINTR) break;
        }
        if (interactive) { tcsetpgrp(0, shellGroup); tcsetattr(0, TCSADRAIN, &shellModes); }
        int result = s.result;
        if (s.job.status == JobStatus::Done) { table.removeJob(id); states.erase(id); }
        else { s.job.background = true; std::cout << '[' << id << "] Stopped\n"; }
        return result;
    }
public:
    JobControl() {
        struct sigaction action{}; action.sa_handler = requestShellStop;
        sigemptyset(&action.sa_mask);
        sigaction(SIGTERM, &action, nullptr); sigaction(SIGHUP, &action, nullptr);
        if (interactive) {
            // Only initialize job control when this shell owns the terminal.
            while (tcgetpgrp(0) != getpgrp()) kill(-getpgrp(), SIGTTIN);
            for (int sig : {SIGINT, SIGQUIT, SIGTSTP, SIGTTIN, SIGTTOU}) signal(sig, SIG_IGN);
            setpgid(0, 0); shellGroup = getpgrp();
            tcsetpgrp(0, shellGroup); tcgetattr(0, &shellModes);
        }
    }
    ~JobControl() { shutdown(); }
    void reap() {
        int status; pid_t pid;
        while ((pid = waitpid(-1, &status, WNOHANG | WUNTRACED | WCONTINUED)) > 0) update(pid, status);
        for (auto it = states.begin(); it != states.end();) {
            if (it->second.job.status == JobStatus::Done) {
                std::cout << '[' << it->first << "] Done - " << it->second.job.commandLine << std::endl;
                table.removeJob(it->first); it = states.erase(it);
            } else ++it;
        }
    }
    void list() { reap(); table.listJobs(); }
    int resume(int id, bool background) {
        reap();
        if (!states.count(id)) { std::cerr << "mini-shell: no such job\n"; return 1; }
        auto& s = states.at(id);
        if (!background && interactive) tcsetpgrp(0, s.job.pgid);
        if (kill(-s.job.pgid, SIGCONT) == -1) {
            perror("mini-shell: SIGCONT"); if (interactive) tcsetpgrp(0, shellGroup); return 1;
        }
        for (auto& item : s.status) if (item.second == 1) item.second = 0;
        s.job.status = JobStatus::Running; s.job.background = background;
        table.updateJobStatus(id, JobStatus::Running);
        return background ? 0 : waitJob(id);
    }
    int launch(const Pipeline& pipeline, const std::string& line) {
        std::cout.flush(); std::cerr.flush();
        std::vector<pid_t> pids; pid_t pgid = 0; int previous = -1;
        int gate[2]; if (pipe(gate) == -1) { perror("pipe"); return 1; }
        bool failed = false;
        for (std::size_t i = 0; i < pipeline.commands.size(); ++i) {
            int fds[2] = {-1, -1}; bool next = i + 1 < pipeline.commands.size();
            if (next && pipe(fds) == -1) { failed = true; break; }
            pid_t pid = fork();
            if (pid == -1) { if (next) { close(fds[0]); close(fds[1]); } failed = true; break; }
            if (pid == 0) {
                close(gate[1]); setpgid(0, pgid ? pgid : getpid());
                for (int sig : {SIGINT, SIGQUIT, SIGTSTP, SIGTTIN, SIGTTOU, SIGCHLD, SIGTERM, SIGHUP}) signal(sig, SIG_DFL);
                if (previous != -1 && dup2(previous, 0) == -1) _exit(1);
                if (i == 0 && pipeline.background && !interactive &&
                    pipeline.commands[i].inputFile.empty() &&
                    !process::redirectFile("/dev/null", O_RDONLY, STDIN_FILENO, "Input")) {
                    _exit(1);
                }
                if (next && dup2(fds[1], 1) == -1) _exit(1);
                if (previous != -1) close(previous);
                if (next) { close(fds[0]); close(fds[1]); }
                char byte; while (read(gate[0], &byte, 1) == -1 && errno == EINTR) {}
                close(gate[0]);
                const auto& cmd = pipeline.commands[i];
                if (!process::applyRedirections(cmd)) _exit(1);
                std::vector<char*> args;
                for (const auto& arg : cmd.args) args.push_back(const_cast<char*>(arg.c_str()));
                args.push_back(nullptr); execvp(args[0], args.data());
                perror(("mini-shell: " + cmd.args[0]).c_str()); _exit(127);
            }
            if (!pgid) pgid = pid;
            setpgid(pid, pgid); pids.push_back(pid);
            if (previous != -1) close(previous);
            previous = next ? fds[0] : -1;
            if (next) close(fds[1]);
        }
        if (previous != -1) close(previous);
        close(gate[0]);
        if (failed) {
            if (pgid) kill(-pgid, SIGKILL);
            close(gate[1]);
            for (pid_t pid : pids) while (waitpid(pid, nullptr, 0) == -1 && errno == EINTR) {}
            std::cerr << "mini-shell: cannot launch pipeline\n"; return 1;
        }
        int id = table.addJob(pids, pgid, line, pipeline.background);
        State s; s.job = *table.findJob(id);
        for (auto pid : pids) s.status[pid] = 0;
        states.emplace(id, s);
        if (!pipeline.background && interactive) tcsetpgrp(0, pgid);
        close(gate[1]); // Release children only after foreground ownership is ready.
        if (pipeline.background) { std::cout << '[' << id << "] " << pgid << '\n'; return 0; }
        return waitJob(id);
    }
    void shutdown() {
        for (const auto& item : states) { kill(-item.second.job.pgid, SIGHUP); kill(-item.second.job.pgid, SIGCONT); }
        // Bounded shutdown: no abandoned child may keep a GUI PTY open.
        for (const auto& item : states) kill(-item.second.job.pgid, SIGKILL);
        for (const auto& item : states) for (pid_t pid : item.second.job.pids)
            if (item.second.status.at(pid) != 2) while (waitpid(pid, nullptr, 0) == -1 && errno == EINTR) {}
        states.clear();
    }
};
