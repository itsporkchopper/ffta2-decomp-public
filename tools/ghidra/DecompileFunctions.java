// Decompile the functions named in a list file into OUTDIR/<name>.c.
// Args: OUTDIR LISTFILE (lines "name [addr size]", hex). With an extent,
// the function's body is first set to it, removing functions that
// analysis created (not ELF symbols) inside it (a loop label, for one),
// and branches within the extent lose their call/return flow overrides.
//@category ffta2
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.FlowOverride;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.SourceType;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public class DecompileFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path out = Paths.get(args[0]);
        Files.createDirectories(out);
        Map<String, long[]> want = new HashMap<>();
        for (String line : Files.readAllLines(Paths.get(args[1]))) {
            String[] p = line.trim().split("\\s+");
            if (p[0].isEmpty()) {
                continue;
            }
            want.put(p[0], p.length >= 3
                ? new long[] {Long.parseLong(p[1], 16), Long.parseLong(p[2], 16)} : null);
        }
        FunctionManager fm = currentProgram.getFunctionManager();
        AddressSpace space = currentProgram.getAddressFactory().getDefaultAddressSpace();
        int fixed = 0, unflowed = 0;
        for (Map.Entry<String, long[]> e : want.entrySet()) {
            long[] ext = e.getValue();
            if (ext == null || ext[1] <= 0) {
                continue;
            }
            Address start = space.getAddress(ext[0]);
            Function f = fm.getFunctionAt(start);
            if (f == null) {
                continue;
            }
            AddressSet body = new AddressSet(start, start.add(ext[1] - 1));
            InstructionIterator ins = currentProgram.getListing().getInstructions(body, true);
            while (ins.hasNext()) {
                Instruction in = ins.next();
                Address[] to = in.getFlows();
                if (in.getFlowOverride() == FlowOverride.NONE || to.length == 0) {
                    continue;
                }
                boolean inside = true;
                for (Address t : to) {
                    inside &= body.contains(t);
                }
                if (inside) {
                    in.setFlowOverride(FlowOverride.NONE);
                    unflowed++;
                }
            }
            if (f.getBody().equals(body)) {
                continue;
            }
            List<Function> inner = new ArrayList<>();
            java.util.Iterator<Function> ov = fm.getFunctionsOverlapping(body);
            while (ov.hasNext()) {
                Function g = ov.next();
                if (!g.getEntryPoint().equals(start)) {
                    inner.add(g);
                }
            }
            boolean ok = true;
            for (Function g : inner) {
                SourceType src = g.getSymbol().getSource();
                boolean auto = src == SourceType.DEFAULT || src == SourceType.ANALYSIS;
                if (!auto || !body.contains(g.getEntryPoint())) {
                    println(e.getKey() + ": extent overlaps " + g.getName() + "; body left as analysed");
                    ok = false;
                }
            }
            if (!ok) {
                continue;
            }
            for (Function g : inner) {
                fm.removeFunction(g.getEntryPoint());
            }
            try {
                f.setBody(body);
                fixed++;
            } catch (Exception ex) {
                println(e.getKey() + ": setBody failed: " + ex.getMessage());
            }
        }
        println("set the symbol extent on " + fixed + " function(s), cleared "
            + unflowed + " internal flow override(s)");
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
        FunctionIterator it = fm.getFunctions(true);
        while (it.hasNext() && !monitor.isCancelled()) {
            Function f = it.next();
            String name = f.getName();
            if (!want.containsKey(name)) {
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
