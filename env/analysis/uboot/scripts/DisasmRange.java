// Disassemble an address range and print instructions.
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.util.task.ConsoleTaskMonitor;

public class DisasmRange extends GhidraScript {
    public void run() throws Exception {
        String a0 = getScriptArgs()[0], a1 = getScriptArgs()[1];
        Address s = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a0);
        Address e = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(a1);
        ConsoleTaskMonitor mon = new ConsoleTaskMonitor();
        InstructionIterator it = currentProgram.getListing().getInstructions(s, true);
        while (it.hasNext()) {
            Instruction i = it.next();
            if (i.getAddress().compareTo(e) >= 0) break;
            if (getInstructionAt(i.getAddress()) == null) {
                new DisassembleCommand(i.getAddress(), null, true).applyTo(currentProgram, mon);
            }
            println(i.getAddress() + "  " + i.toString());
        }
    }
}
