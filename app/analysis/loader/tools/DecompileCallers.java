import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.util.task.ConsoleTaskMonitor;
import java.util.HashSet;
import java.util.Set;

public class DecompileCallers extends GhidraScript {
    public void run() throws Exception {
        DecompInterface ifc = new DecompInterface();
        ifc.toggleCCode(true);
        ifc.setSimplificationStyle("decompile");
        ifc.openProgram(currentProgram);
        ConsoleTaskMonitor mon = new ConsoleTaskMonitor();
        Set<Function> seen = new HashSet<>();
        for (String s : getScriptArgs()) {
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(s);
            for (Reference r : getReferencesTo(a)) {
                Function f = getFunctionContaining(r.getFromAddress());
                if (f == null) { println("xref " + r.getFromAddress() + " (no function)"); continue; }
                println("xref " + r.getFromAddress() + " in " + f.getName());
                if (!seen.add(f)) continue;
                DecompileResults res = ifc.decompileFunction(f, 180, mon);
                if (!res.decompileCompleted()) { println("FAIL " + res.getErrorMessage()); continue; }
                println(res.getDecompiledFunction().getC());
            }
        }
        ifc.dispose();
    }
}
