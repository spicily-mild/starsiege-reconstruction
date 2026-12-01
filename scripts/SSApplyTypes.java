// Starsiege project: create the June 1999 MSVC PDB class layouts as Ghidra data types and type `this` of their methods.
// Input: ghidra/msvc1999_types.tsv from scripts/msvc1999_ghidra_types.py. Run by tools/ghidra_typed on the COPY project
// ghidra/proj_retail_typed (never on ghidra/proj_retail). Types go to category /msvc1999_june. Names stay unchanged.
// Borland __fastcall: `this` is the first parameter, in EAX. The decompiler's parameters are committed first, then parameter 0
// (EAX) is retyped Class* and named this. A function whose first committed parameter is not in EAX is left alone (counted).
// Arguments: <types.tsv> <log file>
//@category Starsiege
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.pcode.HighFunction;
import ghidra.program.model.pcode.HighFunctionDBUtil;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;
import java.util.*;

public class SSApplyTypes extends GhidraScript {
    private PrintWriter log;
    private DataTypeManager dtm;
    private final CategoryPath cat = new CategoryPath("/msvc1999_june");
    private final Map<String, DataType> made = new HashMap<>();

    private void say(String s) { println(s); log.println(s); }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        log = new PrintWriter(new OutputStreamWriter(new FileOutputStream(args[1]), StandardCharsets.UTF_8), true);
        dtm = currentProgram.getDataTypeManager();
        List<String[]> T = new ArrayList<>(); Map<String, List<String[]>> body = new LinkedHashMap<>(); List<String[]> F = new ArrayList<>();
        String cur = null;
        for (String line : Files.readAllLines(Paths.get(args[0]), StandardCharsets.UTF_8)) {
            if (line.isEmpty() || line.startsWith("#")) continue;
            String[] p = line.split("\t", -1);
            if (p[0].equals("T")) { T.add(p); cur = p[2]; body.put(cur, new ArrayList<>()); }
            else if (p[0].equals("M") || p[0].equals("E")) body.get(cur).add(p);
            else if (p[0].equals("F")) F.add(p);
        }
        // pass 1: shells of the right size (pointers and by-value members may refer to any of them)
        for (String[] t : T) {
            String kind = t[1], name = t[2]; int size = Integer.parseInt(t[3]);
            DataType dt;
            if (kind.equals("enum")) {
                EnumDataType e = new EnumDataType(cat, name, 4);
                for (String[] m : body.get(name)) { try { e.add(m[1], Long.parseLong(m[2])); } catch (Exception x) { log.println("enum " + name + " " + m[1] + ": " + x); } }
                dt = e;
            } else if (kind.equals("union")) dt = new UnionDataType(cat, name);
            else dt = new StructureDataType(cat, name, size);
            dt.setDescription("June 1999 MSVC debug build layout (" + t[5] + "), " + t[4] + "; reconstruction evidence");
            made.put(name, dtm.addDataType(dt, DataTypeConflictHandler.REPLACE_HANDLER));
        }
        // pass 2: members
        int members = 0, failed = 0;
        for (String[] t : T) {
            if (t[1].equals("enum")) continue;
            DataType dt = made.get(t[2]);
            for (String[] m : body.get(t[2])) {
                int off = Integer.parseInt(m[1]); String name = m[2].replaceAll("[^A-Za-z0-9_]", "_");
                try {
                    DataType mt = spec(m[3]);
                    if (dt instanceof Union) ((Union) dt).add(mt, mt.getLength(), name, null);
                    else ((Structure) dt).replaceAtOffset(off, mt, mt.getLength(), name, null);
                    members++;
                } catch (Exception x) { failed++; log.println("member " + t[2] + "+" + off + " " + m[2] + " " + m[3] + ": " + x.getMessage()); }
            }
            if (dt instanceof Structure && dt.getLength() != Integer.parseInt(t[3])) say("SIZE CHANGED " + t[2] + " " + dt.getLength() + " != " + t[3]);
        }
        say("types: " + made.size() + ", members placed " + members + ", members failed " + failed);
        // `this`
        DecompInterface ifc = new DecompInterface(); ifc.openProgram(currentProgram);
        int typed = 0, added = 0, notEax = 0, noFunc = 0, noDecomp = 0;
        for (String[] f : F) {
            Function fn = getFunctionAt(toAddr(f[1]));
            if (fn == null) { noFunc++; continue; }
            DataType ptr = new PointerDataType(made.get(f[2]), 4, dtm);
            try {
                DecompileResults r = ifc.decompileFunction(fn, 60, monitor);
                HighFunction hf = r == null ? null : r.getHighFunction();
                if (hf == null) { noDecomp++; continue; }
                HighFunctionDBUtil.commitParamsToDatabase(hf, true, HighFunctionDBUtil.ReturnCommitOption.NO_COMMIT, SourceType.USER_DEFINED);
                Parameter[] ps = fn.getParameters();
                if (ps.length == 0) {
                    fn.replaceParameters(Function.FunctionUpdateType.DYNAMIC_STORAGE_ALL_PARAMS, true, SourceType.USER_DEFINED,
                        new ParameterImpl("this", ptr, currentProgram));
                    added++;
                } else if (ps[0].isRegisterVariable() && ps[0].getRegister().getName().equalsIgnoreCase("EAX")) {
                    ps[0].setDataType(ptr, SourceType.USER_DEFINED);
                    try { ps[0].setName("this", SourceType.USER_DEFINED); } catch (Exception x) { ps[0].setName("this_", SourceType.USER_DEFINED); }
                    typed++;
                } else { notEax++; log.println("first parameter not in EAX: " + f[1] + " " + fn.getName() + " " + ps[0].getVariableStorage()); }
            } catch (Exception x) { log.println("this " + f[1] + " " + fn.getName() + ": " + x); }
        }
        ifc.dispose();
        say("this: typed " + typed + ", added (no parameter seen) " + added + ", first parameter not EAX " + notEax + ", no function " + noFunc + ", no decompile " + noDecomp + " of " + F.size());
        log.close();
    }

    private DataType spec(String s) throws Exception {
        switch (s) {
            case "c1": return CharDataType.dataType;
            case "i1": return SignedByteDataType.dataType;
            case "u1": return ByteDataType.dataType;
            case "i2": return ShortDataType.dataType;
            case "u2": return UnsignedShortDataType.dataType;
            case "i4": return IntegerDataType.dataType;
            case "u4": return UnsignedIntegerDataType.dataType;
            case "i8": return LongLongDataType.dataType;
            case "u8": return UnsignedLongLongDataType.dataType;
            case "f4": return FloatDataType.dataType;
            case "f8": return DoubleDataType.dataType;
            case "b1": return BooleanDataType.dataType;
            case "wc": return WideChar16DataType.dataType;
            case "v": return VoidDataType.dataType;
        }
        if (s.startsWith("p:")) return new PointerDataType(spec(s.substring(2)), 4, dtm);
        if (s.startsWith("a:")) {
            int c = s.indexOf(':', 2); int n = Integer.parseInt(s.substring(2, c)); DataType e = spec(s.substring(c + 1));
            return new ArrayDataType(e, n, e.getLength(), dtm);
        }
        if (s.startsWith("x:")) { int n = Integer.parseInt(s.substring(2)); return new ArrayDataType(Undefined1DataType.dataType, n, 1, dtm); }
        if (s.startsWith("s:")) { DataType d = made.get(s.substring(2)); if (d == null) throw new Exception("unknown type " + s); return d; }
        throw new Exception("bad spec " + s);
    }
}
