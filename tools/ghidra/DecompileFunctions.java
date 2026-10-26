// Decompile the functions named in a list file into OUTDIR/<name>.c.
// Args: OUTDIR LISTFILE (one function name per line).
//@category ffta2
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.HashSet;
import java.util.Set;

public class DecompileFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path out = Paths.get(args[0]);
        Files.createDirectories(out);
        Set<String> want = new HashSet<>(Files.readAllLines(Paths.get(args[1])));
        // A non-returning callee cuts its callers' pseudocode at the call;
        // this project has no such functions, so clear any flag analysis set.
        int cleared = 0;
        FunctionIterator all = currentProgram.getFunctionManager().getFunctions(true);
        while (all.hasNext()) {
            Function f = all.next();
            if (f.hasNoReturn()) {
                f.setNoReturn(false);
                cleared++;
            }
        }
        println("cleared no-return on " + cleared + " function(s)");
        DecompInterface dec = new DecompInterface();
        dec.setOptions(new DecompileOptions());
        dec.openProgram(currentProgram);
        int done = 0, failed = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            String name = f.getName();
            if (!want.contains(name)) {
                continue;
            }
            DecompileResults r = dec.decompileFunction(f, 180, monitor);
            String text;
            if (r != null && r.decompileCompleted() && r.getDecompiledFunction() != null) {
                text = r.getDecompiledFunction().getC();
                done++;
            } else {
                text = "/* decompile failed: " + (r == null ? "no result" : r.getErrorMessage()) + " */\n";
                failed++;
            }
            Files.writeString(out.resolve(name + ".c"), text);
        }
        dec.dispose();
        println("decompiled " + done + ", failed " + failed);
    }
}
