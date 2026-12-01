import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.listing.Function;

public class DumpRefs extends GhidraScript {
    public void run() throws Exception {
        for (String s : getScriptArgs()) {
            Address a = currentProgram.getAddressFactory().getDefaultAddressSpace().getAddress(s);
            println("## refs to " + s);
            for (Reference r : getReferencesTo(a)) {
                Function f = getFunctionContaining(r.getFromAddress());
                println("  " + r.getFromAddress() + " (" + r.getReferenceType() + ") in " + (f==null?"?":f.getName()));
            }
        }
    }
}
