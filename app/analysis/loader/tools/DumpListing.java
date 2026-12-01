import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;

public class DumpListing extends GhidraScript {
    public void run() throws Exception {
        for (String s : getScriptArgs()) {
            String[] p = s.split("-");
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(p[0]);
            Address b = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(p[1]);
            while (a.compareTo(b) <= 0) {
                Instruction ins = getInstructionAt(a);
                if (ins == null) { println(a + ": ???"); a = a.add(1); }
                else { println(ins.getAddress() + ": " + ins.toString()); a = a.add(ins.getLength()); }
            }
        }
    }
}
