// Pre-analysis: turn off Ghidra's guess that a called function never returns.
// The guess marked memset-like helpers (func_02009594, func_020b4e18) as
// non-returning, which cut every caller's body and pseudocode at that call.
//@category ffta2
import ghidra.app.script.GhidraScript;

public class NoNonReturning extends GhidraScript {
    @Override
    public void run() throws Exception {
        setAnalysisOption(currentProgram, "Non-Returning Functions - Discovered", "false");
        println("disabled Non-Returning Functions - Discovered");
    }
}
