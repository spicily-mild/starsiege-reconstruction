// Headless BSim nearest-neighbour search inside ONE program (retail 1.000): for every function with at least MINSIZE bytes, the other
// functions of the same executable whose BSim signature is at least THRESH similar. Output CSV: addr,name,size,match_addr,match_name,similarity,significance
// usage: tools/bsim_similar (wrapper). args: <bsim db url> <out.csv> [thresh=0.7] [minsize=16]
//@category BSim
import java.io.PrintWriter;
import java.net.URL;
import java.util.Iterator;
import ghidra.app.script.GhidraScript;
import ghidra.features.bsim.query.*;
import ghidra.features.bsim.query.description.*;
import ghidra.features.bsim.query.protocol.*;
import ghidra.program.model.listing.*;
public class SimilarFunctions extends GhidraScript {
	@Override
	protected void run() throws Exception {
		String[] a = getScriptArgs();
		double thresh = a.length > 2 ? Double.parseDouble(a[2]) : 0.7;
		long minsize = a.length > 3 ? Long.parseLong(a[3]) : 16;
		URL url = BSimClientFactory.deriveBSimURL(a[0]);
		try (FunctionDatabase db = BSimClientFactory.buildClient(url, false); PrintWriter out = new PrintWriter(a[1])) {
			if (!db.initialize()) { println(db.getLastError().message); return; }
			GenSignatures gs = new GenSignatures(false);
			gs.setVectorFactory(db.getLSHVectorFactory());
			gs.openProgram(currentProgram, null, null, null, null, null);
			FunctionManager fm = currentProgram.getFunctionManager();
			java.util.List<Function> fl = new java.util.ArrayList<>();
			for (Function f : fm.getFunctions(true)) if (!f.isThunk() && f.getBody().getNumAddresses() >= minsize) fl.add(f);
			gs.scanFunctions(fl.iterator(), fl.size(), monitor);
			QueryNearest q = new QueryNearest();
			q.manage = gs.getDescriptionManager();
			q.max = 8; q.thresh = thresh; q.signifthresh = 0.0;
			ResponseNearest r = q.execute(db);
			if (r == null) { println(db.getLastError().message); return; }
			out.println("addr,name,size,match_addr,match_name,similarity,significance");
			for (SimilarityResult sim : r.result) {
				FunctionDescription b = sim.getBase();
				Function bf = fm.getFunctionAt(toAddr(b.getAddress()));
				long size = bf == null ? 0 : bf.getBody().getNumAddresses();
				for (SimilarityNote n : sim) {
					FunctionDescription m = n.getFunctionDescription();
					if (m.getAddress() == b.getAddress()) continue;
					out.printf("0x%x,%s,%d,0x%x,%s,%.3f,%.1f%n", b.getAddress(), b.getFunctionName(), size, m.getAddress(), m.getFunctionName(), n.getSimilarity(), n.getSignificance());
				}
			}
			gs.dispose();
		}
	}
}
