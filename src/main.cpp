#include <iostream>
#include <string>
#include "parser/parser.h"
#include "builtins/builtins.h"
#include "jobs/job_control.h"
#include <poll.h>

using namespace std;

// Return true only for a supported exit request. Reject unsupported execution
// forms before any built-in can change the shell's state.
bool dispatchPipeline(const Pipeline& pipeline, JobControl& jobs, const string& line, int& lastStatus){
    if(pipeline.commands.empty()){
        return false;
    }

    if(pipeline.commands.size() > 1){
        // Validate every stage before starting any process.
        for(const Command& stage : pipeline.commands){
            if(stage.args.empty() || stage.args[0].empty()){
                lastStatus = 2;
                cerr << "mini-shell: empty command name in pipeline" << endl;
                return false;
            }
            if(isBuiltin(stage.args[0]) || stage.args[0] == "jobs" || stage.args[0] == "fg" || stage.args[0] == "bg"){
                lastStatus = 2;
                cerr << "mini-shell: built-ins in pipelines are not supported yet" << endl;
                return false;
            }

        }
        cout.flush();
        lastStatus = jobs.launch(pipeline, line);
        return false;
    }

    const Command& command = pipeline.commands.front();
    if(command.args.empty()){
        return false;
    }
    const string& name = command.args[0];
    if(name.empty()){
        lastStatus = 2;
        cerr << "mini-shell: empty command name" << endl;
        return false;
    }
    if(isBuiltin(name) && (!command.inputFile.empty() || !command.outputFile.empty())){
        lastStatus = 2;
        cerr << "mini-shell: redirection for built-ins is not supported yet" << endl;
        return false;
    }
    const bool jobBuiltin = name == "jobs" || name == "fg" || name == "bg";
    if ((isBuiltin(name) || jobBuiltin) && pipeline.background) {
        lastStatus = 2;
        cerr << "mini-shell: built-ins cannot run in background\n"; return false;
    }
    if (jobBuiltin) {
        lastStatus = 2;
        if (!command.inputFile.empty() || !command.outputFile.empty()) {
            cerr << "mini-shell: redirection for built-ins is not supported yet\n"; return false;
        }
        if (name == "jobs" && command.args.size() == 1) { jobs.list(); lastStatus = 0; }
        else if (name != "jobs" && command.args.size() == 2) {
            string id = command.args[1]; if (!id.empty() && id[0] == '%') id.erase(0, 1);
            try {
                size_t end; int value = stoi(id, &end);
                if (end != id.size() || value <= 0) throw invalid_argument("job");
                lastStatus = jobs.resume(value, name == "bg");
            } catch (const exception&) { cerr << "mini-shell: invalid job ID\n"; }
        } else cerr << "mini-shell: usage: jobs | fg %job | bg %job\n";
        return false;
    }
    const BuiltinResult result = dispatchBuiltin(command.args, lastStatus);
    if(result == BuiltinResult::ExitRequested){
        return true;
    }
    if(result == BuiltinResult::Handled){
        return false;
    }
    cout.flush();
    lastStatus = jobs.launch(pipeline, line);
    return false;
}

int main(){
    string input;
    JobControl jobs;
    int lastStatus = 0;

    while (true){
        cout << "mini-shell> " << flush;
        input.clear();
        bool eof = false;
        while (!shellStopRequested) {
            pollfd fd{STDIN_FILENO, POLLIN, 0};
            int ready = poll(&fd, 1, 100);
            jobs.reap();
            if (ready < 0) { if (errno == EINTR) continue; perror("mini-shell: poll"); return 1; }
            if (!ready) continue;
            char c; ssize_t count = read(STDIN_FILENO, &c, 1);
            if (count == 0) { eof = true; break; }
            if (count < 0) { if (errno == EINTR) continue; perror("mini-shell: read"); return 1; }
            if (c == '\n') break;
            input += c;
        }
        if (shellStopRequested || (eof && input.empty())) break;
        if(input.find_first_not_of(" \t\r\n\v\f") == string::npos){
            continue;
        }

        const ParseResult result = parseCommandLine(input);
        if(!result.success){
            lastStatus = 2;
            cerr << "mini-shell: " << result.error << endl;
            continue;
        }
        if(dispatchPipeline(result.pipeline, jobs, input, lastStatus)){
            break;
        }
    }

    return lastStatus;
}
