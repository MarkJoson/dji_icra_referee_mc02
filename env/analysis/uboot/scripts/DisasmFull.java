// Disassemble an address range (step 4) and print instructions.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.util.task.ConsoleTaskMonitor;

public class DisasmFull extends GhidraScript {
    public void run() throws Exception {
        String a0 = getScriptArgs()[0], a1 = getScriptArgs()[1];
        Address s = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a0);
        Address e = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a1);
        ConsoleTaskMonitor mon = new ConsoleTaskMonitor();
        Address cur = s;
        while (cur.compareTo(e) < 0) {
            Instruction i = getInstructionAt(cur);
            if (i == null) {
                new DisassembleCommand(cur, null, true).applyTo(currentProgram, mon);
                i = getInstructionAt(cur);
            }
            if (i == null) { println(cur + "  ????"); cur = cur.add(4); continue; }
            println(i.getAddress() + "  " + i.toString());
            cur = i.getAddress().add(i.getLength());
        }
    }
}
