// Starsiege project: apply names, set the Borland register convention, export decompiled C.
// Run headless through run_ghidra_export.bat, or from Ghidra's Script Manager.
// Arguments: <names.tsv> <output folder> [address list file]
// Output is Ghidra's reconstruction of the machine code, not original source.
//@category Starsiege
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.PrototypeModel;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.listing.VariableStorage;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.lang.reflect.Method;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class SSExport extends GhidraScript {

    private PrintWriter log;

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String namesFile = args.length > 0 ? args[0] : "C:\\claude\\ss_names.tsv";
        String outDir = args.length > 1 ? args[1] : "C:\\claude\\ghidra_export";
        String onlyFile = args.length > 2 ? args[2] : null;
        Files.createDirectories(Paths.get(outDir));
        log = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outDir + File.separator + "ss_log.txt"), StandardCharsets.UTF_8), true);
        say("program: " + currentProgram.getName() + "  compiler spec: " + currentProgram.getCompilerSpec().getCompilerSpecID());

        String borland = findRegisterConvention();
        applyNames(namesFile, borland);
        exportC(outDir, onlyFile);
        say("finished");
        log.close();
    }

    private void say(String s) { println(s); log.println(s); }

    // Find a calling convention whose first two register inputs are EAX and EDX (Borland register / fastcall).
    private String findRegisterConvention() {
        String found = null;
        for (PrototypeModel pm : currentProgram.getCompilerSpec().getCallingConventions()) {
            List<String> regs = new ArrayList<>();
            try {
                Method m = pm.getClass().getMethod("getPotentialInputRegisterStorage", ghidra.program.model.listing.Program.class);
                Object r = m.invoke(pm, currentProgram);
                for (Object o : (Object[]) r) {
                    VariableStorage vs = (VariableStorage) o;
                    regs.add(vs.isRegisterStorage() ? vs.getRegister().getName() : vs.toString());
                }
            } catch (Throwable t) {
                regs.add("? (" + t.getClass().getSimpleName() + ")");
            }
            say("convention " + pm.getName() + " input registers " + regs);
            if (found == null && regs.size() >= 2 && regs.get(0).equalsIgnoreCase("EAX") && regs.get(1).equalsIgnoreCase("EDX")) {
                found = pm.getName();
            }
        }
        say(found == null
            ? "WARNING: no EAX/EDX convention in this compiler spec; arguments in the decompiled code will be wrong. Re-import with -cspec borlandcpp."
            : "using convention " + found + " for all functions without a user-set convention");
        return found;
    }

    private void applyNames(String namesFile, String conv) throws Exception {
        int renamed = 0, created = 0, notStart = 0, convSet = 0, inside = 0;
        File nf = new File(namesFile);
        if (nf.exists()) {
            for (String line : Files.readAllLines(nf.toPath(), StandardCharsets.UTF_8)) {
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] p = line.split("\t", -1);
                if (p.length < 2) continue;
                Address a = toAddr(p[0]);
                Function f = getFunctionAt(a);
                if (f == null) {
                    // an address inside an existing function's body is not made a function: createFunction would cut that
                    // function in two (retail 0x45323e: a table row one byte into a push sequence, inside 0x4531cc)
                    Function in = getFunctionContaining(a);
                    if (in != null) {
                        inside++; say("inside an existing function, left alone: " + p[0] + " in " + in.getName() + " @ " + in.getEntryPoint());
                        continue;
                    }
                    try { f = createFunction(a, null); } catch (Exception e) { f = null; }
                    if (f != null) created++;
                }
                if (f == null) { notStart++; say("not a function start: " + p[0] + " " + p[1]); continue; }
                if (p.length > 3 && !p[3].isEmpty()) {
                    // one copy of each comment line (earlier runs appended the same line on every run)
                    String old = f.getComment();
                    LinkedHashSet<String> lines = new LinkedHashSet<>();
                    if (old != null) lines.addAll(Arrays.asList(old.split("\n")));
                    boolean ssmap = old != null && old.contains("[SS-map]");
                    if (!ssmap) lines.add(p[3]);
                    String now = String.join("\n", lines);
                    if (!now.equals(old)) f.setComment(now);
                }
                if (p[1].isEmpty() || !f.getName().startsWith("FUN_")) continue;
                String name = p[1].replaceAll("[^A-Za-z0-9_]", "_");
                for (int i = 0; i < 50; i++) {
                    try { f.setName(i == 0 ? name : name + "_" + i, SourceType.USER_DEFINED); renamed++; break; }
                    catch (ghidra.util.exception.DuplicateNameException e) { /* try next suffix */ }
                    catch (ghidra.util.exception.InvalidInputException e) { log.println("bad name " + name); break; }
                }
            }
        } else {
            say("names file not found: " + namesFile);
        }
        if (conv != null) {
            FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
            while (it.hasNext()) {
                Function f = it.next();
                if (f.isThunk() || f.isExternal()) continue;
                try { f.setCallingConvention(conv); convSet++; } catch (Exception e) { /* keep default */ }
            }
        }
        say("names: renamed " + renamed + ", functions created " + created + ", not function starts " + notStart + ", inside an existing function " + inside + ", convention set on " + convSet);
    }

    private void exportC(String outDir, String onlyFile) throws Exception {
        Set<Long> only = null;
        if (onlyFile != null && new File(onlyFile).exists()) {
            only = new HashSet<>();
            for (String l : Files.readAllLines(Paths.get(onlyFile))) {
                l = l.trim();
                if (!l.isEmpty() && !l.startsWith("#")) only.add(Long.decode(l.startsWith("0x") ? l : "0x" + l));
            }
            say("exporting only " + only.size() + " listed functions");
        }
        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);
        Map<Long, PrintWriter> files = new TreeMap<>();
        PrintWriter index = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outDir + File.separator + "index.tsv"), StandardCharsets.UTF_8));
        index.println("addr\tname\tfile\tstatus");
        int ok = 0, bad = 0, n = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext()) {
            if (monitor.isCancelled()) break;
            Function f = it.next();
            if (f.isThunk() || f.isExternal()) continue;
            long ea = f.getEntryPoint().getOffset();
            if (only != null && !only.contains(ea)) continue;
            long block = ea & ~0xFFFFL;
            String fname = String.format("ss_%06X.c", block);
            PrintWriter w = files.get(block);
            if (w == null) {
                w = new PrintWriter(new OutputStreamWriter(new FileOutputStream(outDir + File.separator + fname), StandardCharsets.UTF_8));
                w.println("// Ghidra decompilation of Starsiege_1004.exe, block " + String.format("%06X", block) + ". Reconstruction, not original source.");
                files.put(block, w);
            }
            String status;
            DecompileResults r = ifc.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted() && r.getDecompiledFunction() != null) {
                w.println("\n// ==== " + f.getName() + " @ " + String.format("0x%06X", ea) + (f.getComment() != null ? "\n// " + f.getComment().replace("\n", "\n// ") : ""));
                w.println(r.getDecompiledFunction().getC());
                status = "ok"; ok++;
            } else {
                w.println("\n// ==== " + f.getName() + " @ " + String.format("0x%06X", ea) + " : decompile failed: " + (r == null ? "null" : r.getErrorMessage()));
                status = "failed"; bad++;
            }
            index.println(String.format("0x%06X", ea) + "\t" + f.getName() + "\t" + fname + "\t" + status);
            if (++n % 500 == 0) { say("decompiled " + n + " (ok " + ok + ", failed " + bad + ")"); index.flush(); }
        }
        for (PrintWriter w : files.values()) w.close();
        index.close();
        ifc.dispose();
        say("export: ok " + ok + ", failed " + bad + ", files " + files.size() + " in " + outDir);
    }
}
