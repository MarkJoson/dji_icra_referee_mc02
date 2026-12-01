import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.util.task.ConsoleTaskMonitor;

public class DecompileAt extends GhidraScript {
    public void run() throws Exception {
        DecompInterface ifc = new DecompInterface();
        ifc.toggleCCode(true);
        ifc.setSimplificationStyle("decompile");
        ifc.openProgram(currentProgram);
        ConsoleTaskMonitor mon = new ConsoleTaskMonitor();
        for (String s : getScriptArgs()) {
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(s);
            if (getInstructionAt(a) == null) {
                DisassembleCommand cmd = new DisassembleCommand(a, null, true);
                cmd.applyTo(currentProgram, mon);
            }
            Function f = getFunctionAt(a);
            if (f == null) f = createFunction(a, null);
            if (f == null) { System.out.println("=== " + s + " : no function"); continue; }
            System.out.println("===== " + s + " " + f.getName());
            DecompileResults r = ifc.decompileFunction(f, 180, mon);
            if (!r.decompileCompleted()) { System.out.println("FAIL: " + r.getErrorMessage()); continue; }
            System.out.println(r.getDecompiledFunction().getC());
        }
        ifc.dispose();
    }
}
